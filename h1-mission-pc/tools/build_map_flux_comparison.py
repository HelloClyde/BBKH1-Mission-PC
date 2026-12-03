"""Export a review-only gallery for three high-redraw ground materials and center-tile seams."""
import argparse,json,os
from pathlib import Path
from urllib.parse import quote
from restore_map_lora import sha,write_json


def main():
    """Keep the original comparison and installed game intact while presenting both FLUX strengths."""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo',type=Path,default=Path(__file__).resolve().parents[2])
    parser.add_argument('--pilot',type=Path,required=True);args=parser.parse_args();repo=args.repo.resolve();pilot=args.pilot.resolve()
    result=json.loads((pilot/'result.json').read_text());plan=json.loads((pilot/'plan.json').read_text())
    if not result['complete']:raise ValueError('Ground pilot is incomplete')
    out=repo/'docs/map-flux-comparison';out.mkdir(parents=True,exist_ok=True);allowed=set();cases=[]
    def url(path):
        path=path.resolve()
        if not path.is_relative_to(repo) or not path.is_file():raise ValueError('Invalid comparison source')
        relative=quote(os.path.relpath(path,out).replace('\\','/'),safe='/._-');allowed.add(relative);return relative
    for case in result['cases']:
        job=case['job'];folder=pilot/job['name'];variants=[]
        for variant in case['variants']:
            strength=variant['denoise'];root=folder/('strength-'+str(strength).replace('.',''))
            if sha(root/'context.png')!=variant['context_sha256'] or sha(root/'center.png')!=variant['center_sha256']:
                raise ValueError('FLUX candidate changed after completion')
            variants.append(dict(strength=strength,steps=variant['steps'],context=url(root/'context.png'),
                center=url(root/'center.png'),replace=url(root/'center-replaced.png'),native=url(root/'tile-rgb.png')))
        cases.append(dict(id=job['id'],label=job['label'],slot=job['slot'],map_id=job['map_id'],
            position=[job['x'],job['y']],originalContext=url(folder/'original-context.png'),
            currentContext=url(folder/'current-context.png'),originalCenter=url(folder/'original-center.png'),
            currentCenter=url(folder/'current-center.png'),variants=variants))
    data=dict(format='h1-map-flux-pilot-gallery',version=1,pilot_only=True,game_installed=False,cases=cases,
        allowedImages=sorted(allowed),model=plan['model'],seed=42,context=[192,96],contextPixels=[1152,576],
        inferencePixels=[2304,1152],center=[64,32],centerPixels=[384,192])
    write_json(out/'viewer.json',data)
    template=Path(__file__).with_name('map_flux_comparison_template.html').read_text(encoding='utf-8')
    (out/'index.html').write_text(template.replace('__MAP_FLUX_DATA__',json.dumps(data,ensure_ascii=False).replace('<','\\u003c')),encoding='utf-8')
    print(f'Ground comparison ready: {len(cases)} materials, six candidates, {len(allowed)} images.')


if __name__=='__main__':main()
