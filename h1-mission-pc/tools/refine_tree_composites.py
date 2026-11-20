"""Keep generated composite geometry and transfer only bounded, compatible Tile microtexture."""
import argparse,hashlib,json,shutil
from pathlib import Path
from PIL import Image
from merge_surface_profile import copy_immutable
from mission_assets.comfy_batch import atomic_json
from mission_assets.hybrid_plan import atomic_png
from mission_assets.tree_cutout import fuse_tree_microdetail,match_tree_variant_colors
from restore_tree_family import original_rgba


def read(path):
    """Load a recorded candidate, not server history that may have been reset."""
    return json.loads(path.read_text(encoding='utf-8'))


def digest(path):
    """Bind both actual RGB inference records and the precise RGBA detail donors."""
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main():
    """Never apply the original mask; all edge geometry comes from the fresh generated matte."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ['assets','structure','detail','out']:parser.add_argument('--'+name,type=Path,required=True)
    args=parser.parse_args();source,detail,out=[p.resolve() for p in [args.structure,args.detail,args.out]]
    if out.is_relative_to(source) or out.is_relative_to(detail) or out.is_relative_to(args.assets.resolve()):parser.error('Use an independent output')
    entries={r['id']:r for r in read(args.assets/'manifest.json')['entries']}
    structural={k:r for k,r in read(source/'tree-family-completion.json').items() if r['resource_id'] in (8223,8272)}
    donors=read(detail/'tree-family-completion.json')
    if {r['resource_id'] for r in structural.values()}!={8223,8272}:parser.error('Expected the two reviewed composites')
    records={}
    for key,record in structural.items():
        rid=record['resource_id'];folder=out/'tree-family-jobs'/f'{rid:05d}'
        assert digest(source/record['tile'])==record['sha256']
        source_folder=source/'tree-family-jobs'/folder.name;donor_folder=detail/'tree-family-jobs'/folder.name
        if (donor_folder/'detail-donor').exists():
            donor_folder=donor_folder/'detail-donor';donor_record=read(donor_folder/'source-record.json')
        else:donor_record=donors[key]
        for inputs in [source_folder,donor_folder]:
            assert digest(inputs/'tile-rgb.png')==read(inputs/'tile-job.json')['output_sha256']
        shutil.copytree(source_folder,folder,dirs_exist_ok=True,copy_function=copy_immutable)
        shutil.copytree(donor_folder,folder/'detail-donor',dirs_exist_ok=True,copy_function=copy_immutable)
        atomic_json(folder/'detail-donor/source-record.json',donor_record)
        # Preserve the original source-latent RGBA separately before replacing
        # pre-color-rgba with this precisely reproducible postprocess.
        source_rgba=source_folder/('structure-rgba.png' if (source_folder/'structure-rgba.png').exists() else 'pre-color-rgba.png')
        copy_immutable(source_rgba,folder/'structure-rgba.png')
        with Image.open(folder/'structure-rgba.png') as im:structure=im.convert('RGBA')
        with Image.open(folder/'detail-donor/pre-color-rgba.png') as im:donor=im.convert('RGBA')
        before,fusion=fuse_tree_microdetail(structure,donor)
        original=original_rgba(args.assets/entries[rid]['editable'])
        result,palette=match_tree_variant_colors(original,before,record['kind'])
        assert result.getchannel('A').tobytes()==structure.getchannel('A').tobytes()
        atomic_png(before,folder/'pre-color-rgba.png');atomic_png(result,out/record['tile'])
        fusion.update(structure_rgba_sha256=digest(folder/'structure-rgba.png'),
            detail_rgba_sha256=digest(folder/'detail-donor/pre-color-rgba.png'),
            detail_prompt_id=donor_record['prompt_id'],source_latent_denoise=.75)
        atomic_json(folder/'detail-fusion.json',fusion);atomic_json(folder/'color-match.json',palette)
        records[key]=dict(record,sha256=digest(out/record['tile']),
            method='FLUX.2 Tile microdetail + generated source-latent structure + fresh BiRefNet + source palette',
            detail_fusion=fusion,requires_visual_review=True)
        for bg,name in [((35,35,35),'dark'),((245,245,245),'light')]:
            im=result.copy();im.thumbnail((1100,1000),Image.Resampling.LANCZOS)
            preview=Image.new('RGB',im.size,bg);preview.paste(im,(0,0),im);preview.save(folder/f'review-{name}.jpg',quality=95)
    atomic_json(out/'tree-family-completion.json',records)
    profile=read(source/'profile.json');profile['resources']=[r for r in profile['resources'] if r['id'] in (8223,8272)]
    profile['counts']={'resources':2,'unique_frames':2};atomic_json(out/'profile.json',profile)
    plans=read(source/'rgb-completion.json');atomic_json(out/'rgb-completion.json',{k:v for k,v in plans.items() if int(k) in (8223,8272)})
    print('Refined2 composites; new alpha and all edge RGB preserved before palette match')


if __name__=='__main__':main()
