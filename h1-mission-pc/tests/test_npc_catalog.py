"""Catch missing NPCs, original-frame fallbacks and truncated native actor textures."""

import json
from pathlib import Path
import struct
import sys
import tempfile
import unittest

from PIL import Image

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from mission_assets.npc_catalog import NPC_OPERANDS,TEXTURE_HEADER,coverage,script_npc_references


class NpcCatalogTests(unittest.TestCase):
    """Protect the source-reference inventory and the complete-direction release gate."""

    def test_spawn_reference_matches_production_operand_layout_and_rejects_bad_records(self):
        with tempfile.TemporaryDirectory() as directory:
            root=Path(directory)
            def command(name,descriptor=3145,direction=0):
                return b'\x0a'+name+b'\0'+NPC_OPERANDS.pack(descriptor,1,28,165,direction,5,5,28,165,2,2,3016)
            data=command('欧灵'.encode('gbk'))+command(b'bad',direction=8)+command(b'other',descriptor=9999)+command(b'\xff\xff')
            (root/'100.script').write_bytes(data)
            manifest=dict(entries=[dict(id=100,type=2,editable='100.script')])
            references=script_npc_references(root,manifest,[dict(descriptor=3145,image_id=3143)])
            self.assertEqual(len(references),1)
            self.assertEqual((references[0]['name'],references[0]['image_id'],references[0]['column'],references[0]['row']),('欧灵',3143,28,165))

    def test_complete_pngs_directions_and_native_file_are_all_required(self):
        with tempfile.TemporaryDirectory() as directory:
            root=Path(directory);(root/'data/textures').mkdir(parents=True)
            layout=dict(image_id=3143,descriptor=3145,frame_width=8,frame_height=8,columns=3,rows=2)
            catalog=dict(npc_layouts=[layout])
            paths=[]
            for index in range(6):
                path=f'{index}.png';Image.new('RGBA',(43,42),(30,80,100,255)).save(root/path);paths.append(path)
            resource=dict(id=3143,width=43,height=42,columns=3,rows=2,tiles=paths.copy())
            profile=dict(render=[2560,1440],resources=[resource],provenance={})
            profile_path=root/'profile.json'
            profile_path.write_text(json.dumps(profile),encoding='utf-8')
            report_path=root/'actor-completion.json'
            report_path.write_text(json.dumps(dict(reports=[dict(resource_id=3143,direction=0,poses=3)])),encoding='utf-8')
            self.assertEqual(coverage(catalog,profile_path)['ready'],0)
            report_path.write_text(json.dumps(dict(reports=[dict(resource_id=3143,direction=d,poses=3) for d in range(2)])),encoding='utf-8')
            resource['tiles'][-1]=dict(original_frame=5)
            profile_path.write_text(json.dumps(profile),encoding='utf-8')
            self.assertEqual(coverage(catalog,profile_path)['ready'],0)
            resource['tiles'][-1]=paths[-1]
            profile_path.write_text(json.dumps(profile),encoding='utf-8')
            self.assertEqual(coverage(catalog,profile_path)['ready'],1)
            self.assertEqual(coverage(catalog,profile_path,root/'data')['ready'],0)
            texture=root/'data/textures/03143.h1tx'
            header=TEXTURE_HEADER.pack(b'H1TX',1,8,8,43,42,3,2)
            texture.write_bytes(header+b'\0'*(43*42*3*2*4))
            self.assertEqual(coverage(catalog,profile_path,root/'data')['ready'],1)
            texture.write_bytes(header+b'\0'*7)
            self.assertEqual(coverage(catalog,profile_path,root/'data')['ready'],0)


if __name__=='__main__':
    unittest.main()
