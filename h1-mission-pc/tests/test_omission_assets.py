"""Protect optical effects, runtime pose ordering and whole-atlas compression boundaries."""

import json
from pathlib import Path
import sys
import tempfile
import unittest

import numpy as np
from PIL import Image,ImageDraw

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from mission_assets.omission_mattes import dual_cutout,optical_alpha,rectangular_guard,restore_shadow_clip,restore_dual_frame
from mission_assets.omission_pack import candidate_frames,compression_tiles
from mission_assets.omission_stills import axis_windows,restore_still
from mission_assets.omission_pack import digest
from mission_assets.textures import TEXTURE_HEADER
from pack_missing_assets import pack_one
from mission_assets.shadow_atlas import restore_shadow_atlas
from apply_missing_assets import merged_profile
from mission_assets.omission_edges import border_streaks


class ResizeFixture:
    """Exercise compositing and spatial assembly only; this is not model acceptance."""
    def run(self,engine,images,size,path,**kwargs):
        import io,hashlib
        outputs=[]
        for image in images:
            stream=io.BytesIO();image.resize(size,Image.Resampling.NEAREST).save(stream,format='PNG')
            outputs.append(stream.getvalue())
        job=dict(status='complete',prompt_id='unit-fixture',identity=dict(output_order=list(range(len(images)))),
                 output_sha256=[hashlib.sha256(p).hexdigest() for p in outputs])
        Path(path).write_text(json.dumps(job))
        return outputs,job


class OmissionTests(unittest.TestCase):
    def test_dual_background_preserves_colored_half_transparent_and_white_light(self):
        foreground=Image.new('RGBA',(3,1));foreground.putdata([(200,100,50,128),(255,255,255,64),(0,0,0,0)])
        inputs=[]
        for color in (0,255):
            board=Image.new('RGBA',foreground.size,(color,color,color,255));board.alpha_composite(foreground)
            inputs.append(board.convert('RGB'))
        restored=dual_cutout(*inputs)
        self.assertTrue(all(abs(a-b)<=2 for a,b in zip(restored.getpixel((0,0)),(200,100,50,128))))
        self.assertEqual(restored.getpixel((1,0)),(255,255,255,64))
        self.assertEqual(restored.getpixel((2,0)),(0,0,0,0))

    def test_padding_guard_preserves_new_contour_and_removes_border_line(self):
        source=Image.new('RGBA',(20,20));ImageDraw.Draw(source).rectangle((8,8,11,11),fill='red')
        candidate=Image.new('RGBA',(100,100));candidate.putpixel((30,45),(90,40,10,180))
        ImageDraw.Draw(candidate).line((0,0,99,0),fill='white')
        result=rectangular_guard(candidate,source)
        self.assertEqual(result.getpixel((30,45)),(90,40,10,180))
        self.assertEqual(result.getpixel((50,0)),(0,0,0,0))
        self.assertEqual(source.getpixel((6,9))[3],0)

    def test_inward_guard_bounds_at_noninteger_scale_keep_new_detail(self):
        source=Image.new('RGBA',(30,30));ImageDraw.Draw(source).rectangle((10,10,15,15),fill='red')
        candidate=Image.new('RGBA',(167,159),(90,70,50,180))
        result=rectangular_guard(candidate,source,padding=8,round_inward=True)
        box=result.getchannel('A').getbbox();sx,sy=167/30,159/30
        self.assertGreaterEqual(box[0]/sx,2);self.assertGreaterEqual(box[1]/sy,2)
        self.assertLessEqual(box[2]/sx,24);self.assertLessEqual(box[3]/sy,24)
        # New detail outside the old silhouette remains; the old alpha is not pasted.
        self.assertEqual(source.getpixel((6,9))[3],0)
        self.assertEqual(result.getpixel((round(6*sx),round(9*sy))),candidate.getpixel((round(6*sx),round(9*sy))))

    def test_shadow_opaque_core_and_clean_white_background(self):
        rgb=Image.new('RGB',(100,100),'white');ImageDraw.Draw(rgb).rectangle((30,30,70,70),fill='black')
        alpha=optical_alpha(rgb)
        self.assertEqual(alpha.getpixel((50,50)),255)
        self.assertEqual(alpha.getpixel((5,5)),0)

    def test_runtime_grid_reassembles_rounding_without_pose_bleed_or_gaps(self):
        with tempfile.TemporaryDirectory() as directory:
            root=Path(directory);frames=[]
            colors=[(255,0,0,120),(0,255,0,160),(0,0,255,200),
                    (255,255,0,255),(255,0,255,90),(0,255,255,70)]
            for i,color in enumerate(colors):
                path=root/f'{i}.png';Image.new('RGBA',(4,4),color).save(path);frames.append(path)
            record=dict(virtual=dict(columns=3,rows=2),size=[11,7],full_target=[11,7],columns=1,rows=1)
            tiles=list(compression_tiles(record,frames));self.assertEqual(len(tiles),1)
            for row,y in enumerate((1,5)):
                for col,x in enumerate((1,5,9)):
                    self.assertEqual(tiles[0].getpixel((x,y)),colors[row*3+col])
            self.assertGreater(np.asarray(tiles[0])[:,:,3].min(),0)

    def test_partial_direction_grid_cannot_be_packaged(self):
        with tempfile.TemporaryDirectory() as directory:
            root=Path(directory);folder=root/'shadow-results/03002/direction-0';folder.mkdir(parents=True)
            Image.new('RGBA',(5,5),'black').save(folder/'0.png')
            (folder/'result.json').write_text(json.dumps(dict(rgba=['0.png'],source_mask_reapplied=False)))
            record=dict(id=3002,kind='shadow',virtual=dict(rows=2,columns=1))
            with self.assertRaises(FileNotFoundError):candidate_frames(root,record)

    def test_spatial_seedvr_contexts_leave_no_rgba_seams(self):
        with tempfile.TemporaryDirectory() as directory:
            source=Image.new('RGBA',(620,300),(180,90,40,128))
            image,report=restore_still(source,(6200,1500),Path(directory),ResizeFixture())
            values=np.asarray(image)
            self.assertEqual(image.size,(6200,1500))
            self.assertLessEqual(int(values[:,:,3].max())-int(values[:,:,3].min()),1)
            self.assertLessEqual(int(values[:,:,0].max())-int(values[:,:,0].min()),1)
            self.assertEqual(len(report['contexts']),2)
            self.assertFalse(report['source_mask_reapplied'])

    def test_spatial_windows_cover_exact_final_edge(self):
        windows=axis_windows(672)
        self.assertEqual(windows[0][0],0);self.assertEqual(windows[-1][1],672)
        self.assertTrue(all(a[1]>b[0] for a,b in zip(windows,windows[1:])))

    def test_flat_shadow_atlas_preserves_duplicate_poses_empty_slots_and_anchor(self):
        with tempfile.TemporaryDirectory() as directory:
            first=Image.new('RGBA',(20,20));ImageDraw.Draw(first).rectangle((8,8,11,11),fill='black')
            second=Image.new('RGBA',(20,20));ImageDraw.Draw(second).rectangle((10,8,13,11),fill='black')
            frames=[first,second,first,Image.new('RGBA',(20,20))]
            results,report=restore_shadow_atlas(frames,(100,100),Path(directory),ResizeFixture())
            self.assertEqual(results[0].tobytes(),results[2].tobytes())
            self.assertIsNone(results[3].getbbox())
            self.assertEqual(results[0].getchannel('A').getbbox(),(40,40,60,60))
            self.assertEqual(results[1].getchannel('A').getbbox(),(50,40,70,60))
            self.assertFalse(report['source_mask_reapplied'])
            self.assertEqual(report['unique_frames'],3)

    def test_external_white_context_is_cropped_without_moving_border_shadow(self):
        with tempfile.TemporaryDirectory() as directory:
            source=Image.new('RGBA',(97,66));ImageDraw.Draw(source).rectangle((0,37,19,52),fill='black')
            images,report=restore_shadow_clip([source],(194,132),Path(directory),ResizeFixture(),external_padding=16)
            self.assertEqual(images[0].size,(194,132))
            self.assertEqual(images[0].getchannel('A').getbbox(),(0,74,40,106))
            self.assertLess(report['geometry']['logical'][0],0)
            self.assertFalse(report['source_mask_reapplied'])

    def test_new_border_streak_is_flagged_but_a_real_source_stem_is_retained(self):
        source=Image.new('RGBA',(20,20));ImageDraw.Draw(source).rectangle((0,8,4,11),fill='black')
        candidate=source.resize((100,100),Image.Resampling.NEAREST)
        ImageDraw.Draw(candidate).line((0,0,0,99),fill='black')
        self.assertIn('left',[f['side'] for f in border_streaks(source,candidate)])
        ImageDraw.Draw(source).line((0,0,0,19),fill='black')
        self.assertEqual(border_streaks(source,candidate),[])

    def test_dual_external_context_preserves_color_soft_alpha_and_original_canvas(self):
        with tempfile.TemporaryDirectory() as directory:
            source=Image.new('RGBA',(10,10));ImageDraw.Draw(source).rectangle((0,3,4,8),fill=(200,100,50,128))
            image,report=restore_dual_frame(source,(20,20),Path(directory),ResizeFixture(),external_padding=16)
            self.assertEqual(image.size,(20,20));self.assertEqual(image.getchannel('A').getbbox(),(0,6,10,18))
            self.assertTrue(all(abs(a-b)<=2 for a,b in zip(image.getpixel((3,10)),(200,100,50,128))))
            self.assertEqual(image.getpixel((19,0)),(0,0,0,0))
            self.assertFalse(report['source_mask_reapplied'])

    def test_offline_native_pack_preserves_bgra_alpha_and_rejects_modified_png(self):
        with tempfile.TemporaryDirectory() as directory:
            root=Path(directory);candidate=root/'candidate';folder=candidate/'completion/09001';folder.mkdir(parents=True)
            image=Image.new('RGBA',(2,1));image.putdata([(20,40,60,80),(90,110,130,150)])
            png=folder/'00000.png';image.save(png)
            record=dict(id=9001,logical=[1,1],size=[2,1],columns=1,rows=1)
            resource=dict(id=9001,width=2,height=1,columns=1,rows=1,tiles=['completion/09001/00000.png'])
            receipt=dict(record=record,resource=resource,output_sha256={resource['tiles'][0]:digest(png)},status='visual-review-required')
            (folder/'resource.json').write_text(json.dumps(receipt))
            metadata=dict(width=1,height=1,tile_width=1,tile_height=1)
            report=pack_one(candidate,record,metadata,root/'native')
            data=(root/'native/09001.h1tx').read_bytes()
            self.assertEqual(TEXTURE_HEADER.unpack_from(data),(b'H1TX',1,1,1,2,1,1,1))
            self.assertEqual(data[TEXTURE_HEADER.size:],bytes([60,40,20,80,130,110,90,150]))
            self.assertTrue(report['review_required']);self.assertFalse(report['models_used_for_pack'])
            image.putpixel((0,0),(0,0,0,0));image.save(png)
            with self.assertRaisesRegex(ValueError,'PNG changed'):pack_one(candidate,record,metadata,root/'native')

    def test_profile_merge_requires_current_review_full_coverage_and_keeps_old_master(self):
        with tempfile.TemporaryDirectory() as directory:
            root=Path(directory);folder=root/'completion/09001';folder.mkdir(parents=True)
            png=folder/'00000.png';Image.new('RGBA',(2,2),'red').save(png)
            resource=dict(id=9001,columns=1,rows=1,width=2,height=2,tiles=['completion/09001/00000.png'])
            jobs=root/'completion/jobs';jobs.mkdir();(jobs/'fixture.json').write_text(json.dumps(dict(
                status='complete',prompt_id='fixture',identity=dict(engine='seedvr'))))
            receipt=dict(record=dict(id=9001,kind='misc'),resource=resource,jobs={'fixture':'jobs/fixture.json'},
                         output_sha256={resource['tiles'][0]:digest(png)})
            path=folder/'resource.json';path.write_text(json.dumps(receipt))
            original=dict(resources=[dict(id=1008,columns=1,rows=1,width=3,height=3,tiles=['kept.png'])],counts={},provenance={})
            frozen=json.dumps(original)
            manifest=dict(entries=[dict(id=i,type=1) for i in (17,1008,9001)])
            index=dict(all_planned_resources=True,resources=[dict(id=9001,receipt='completion/09001/resource.json')])
            review=dict(complete=True,resources={'9001':dict(accepted=True,receipt_sha256=digest(path))})
            profile,report,_=merged_profile(original,manifest,root,index,review)
            self.assertEqual(profile['resources'][0],original['resources'][0]);self.assertEqual(json.dumps(original),frozen)
            self.assertEqual(report['original_images'],3);self.assertEqual(report['native_texture_resources'],2)
            self.assertTrue(profile['complete'])
            review['complete']=False
            with self.assertRaisesRegex(ValueError,'visually accepted'):merged_profile(original,manifest,root,index,review)
            review['complete']=True;review['resources']['9001']['receipt_sha256']='stale'
            with self.assertRaisesRegex(ValueError,'current visual acceptance'):merged_profile(original,manifest,root,index,review)
            review['resources']['9001']['receipt_sha256']=digest(path)
            manifest['entries'].append(dict(id=9999,type=1))
            with self.assertRaisesRegex(ValueError,'Incomplete original image coverage'):merged_profile(original,manifest,root,index,review)


if __name__=='__main__':unittest.main()
