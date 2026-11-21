"""Pack candidate PNG geometry into native H1TX without a model server or GPU."""

import argparse
import hashlib
import json
import os
from pathlib import Path
import uuid

from mission_assets.comfy_batch import atomic_json
from mission_assets.omission_pack import digest
from mission_assets.textures import TEXTURE_HEADER,write_profile_texture


class HashingWriter:
    """Fingerprint bytes as they are serialized, avoiding another full texture read."""
    def __init__(self,stream):
        self.stream=stream;self.sha256=hashlib.sha256();self.length=0
    def write(self,data):
        self.sha256.update(data);self.length+=len(data)
        return self.stream.write(data)


def pack_one(candidate,record,metadata,out):
    """Require unchanged PNGs and native dimensions, then atomically replace one output."""
    receipt_path=candidate/'completion'/f"{record['id']:05d}"/'resource.json'
    receipt=json.loads(receipt_path.read_text())
    if receipt['record']!=record:raise ValueError('Candidate plan identity changed')
    for path,expected in receipt['output_sha256'].items():
        if digest(candidate/path)!=expected:raise ValueError('Candidate PNG changed: '+path)
    resource=receipt['resource'];name=f"{record['id']:05d}.h1tx"
    target=out/name;report_path=out/(name+'.json');receipt_sha=digest(receipt_path)
    expected_header=TEXTURE_HEADER.pack(b'H1TX',1,*record['logical'],*record['size'],record['columns'],record['rows'])
    expected_length=len(expected_header)+4*resource['width']*resource['height']*resource['columns']*resource['rows']
    if report_path.exists() and target.exists():
        previous=json.loads(report_path.read_text())
        stat=target.stat()
        with target.open('rb') as stream:header=stream.read(TEXTURE_HEADER.size)
        if (previous['receipt_sha256']==receipt_sha and stat.st_size==expected_length and
                stat.st_mtime_ns==previous['mtime_ns'] and header==expected_header):
            return previous
        raise ValueError('Existing native candidate changed; inspect before replacing')
    out.mkdir(parents=True,exist_ok=True)
    temporary=target.with_name(target.name+'.'+uuid.uuid4().hex+'.tmp')
    try:
        with temporary.open('wb') as stream:
            writer=HashingWriter(stream)
            geometry=write_profile_texture(writer,resource,metadata,candidate)
            stream.flush();os.fsync(stream.fileno())
        if writer.length!=expected_length:raise ValueError('Native texture length differs from its header')
        temporary.replace(target)
    finally:
        temporary.unlink(missing_ok=True)
    report=dict(id=record['id'],file=name,bytes=writer.length,sha256=writer.sha256.hexdigest(),
                mtime_ns=target.stat().st_mtime_ns,receipt_sha256=receipt_sha,
                geometry=geometry,review_required=receipt['status']!='accepted',models_used_for_pack=False)
    atomic_json(report_path,report)
    return report


def main():
    """Keep candidate packing separate from acceptance and installing into the user's game."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ('assets','candidate','out'):
        parser.add_argument('--'+name,type=Path,required=True)
    parser.add_argument('--resources',type=int,nargs='+')
    args=parser.parse_args();assets=args.assets.resolve();candidate=args.candidate.resolve();out=args.out.resolve()
    if out.is_relative_to(assets) or out.is_relative_to(candidate):
        parser.error('Native textures require a separate output directory')
    index=json.loads((candidate/'candidate-index.json').read_text())
    if digest(assets/'manifest.json')!=index['source_manifest_sha256']:raise ValueError('Source manifest changed')
    if not args.resources and not index['all_planned_resources']:
        parser.error('Partial candidate index: select explicit resources or assemble the full plan')
    available={r['id']:r for r in index['resources']}
    selected=sorted(args.resources or available)
    if set(selected)-available.keys():parser.error('Requested resource is not assembled')
    images={e['id']:e for e in json.loads((assets/'manifest.json').read_text())['entries'] if e['type']==1}
    reports=[]
    for rid in selected:
        receipt=json.loads((candidate/available[rid]['receipt']).read_text())
        record=receipt['record']
        if digest(assets/record['source'])!=record['source_sha256']:raise ValueError('Original image changed')
        result=pack_one(candidate,record,images[rid]['image'],out)
        reports.append(result);print(f"PACKED {len(reports)}/{len(selected)} id={rid} bytes={result['bytes']}",flush=True)
    atomic_json(out/'pack-index.json',dict(format='h1-omission-native-candidates',models_used=False,
        all_planned_resources=index['all_planned_resources'] and len(selected)==len(available),
        complete=False,review_required=True,resources=reports))


if __name__=='__main__':main()
