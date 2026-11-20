"""Guard tree routing, anchors, independent Tile geometry and fresh-mask coverage."""
from pathlib import Path
import json,sys,unittest
from tempfile import TemporaryDirectory
import numpy as np
from PIL import Image,ImageDraw
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from mission_assets.restoration_policy import load_policy,rgb_engine
from mission_assets.tree_cutout import merge_tile_alpha,refine_new_alpha,match_tree_variant_colors,fuse_tree_microdetail
from restore_tree_family import tree_layout,tree_graph,original_rgba
from prepare_tree_fixtures import save_codec,select_view


class TreeFamilyTests(unittest.TestCase):
    def test_composite_detail_adds_texture_without_changing_new_matte_or_edges(self):
        pixels=np.zeros((50,60,4),np.uint8);pixels[5:45,5:55]=[100,110,90,255]
        donor=pixels.copy();donor[5:45:2,5:55,:3]+=7;donor[6:45:2,5:55,:3]-=7
        before=Image.fromarray(pixels);result,report=fuse_tree_microdetail(before,Image.fromarray(donor))
        after=np.asarray(result)
        self.assertTrue(np.array_equal(after[:,:,3],pixels[:,:,3]))
        self.assertTrue(np.array_equal(after[:8],pixels[:8]))
        self.assertGreater(after[16:34,16:44,0].std(),1)
        self.assertGreater(report['changed_pixels'],0)

    def test_legacy_near_magenta_is_removed_without_erasing_pink_blossoms(self):
        source=Image.new('RGBA',(3,1));source.putdata([(252,17,251,255),(248,0,248,255),(245,125,180,255)])
        with TemporaryDirectory() as folder:
            path=Path(folder)/'tree.png';source.save(path);result=original_rgba(path)
        self.assertEqual(list(result.getchannel('A').getdata()),[0,0,255])
        self.assertEqual(result.getpixel((2,0)),(245,125,180,255))

    def test_all_reviewed_tree_variants_use_tile_others_default_seedvr(self):
        policy=load_policy();self.assertEqual(len(policy['trees']),32)
        for rid in policy['trees']:self.assertEqual(rgb_engine(int(rid),policy),'flux2_klein_tile')
        for rid in [1,6,45,46,741,1025,3001,3181]:self.assertEqual(rgb_engine(rid,policy),'seedvr')

    def test_inference_padding_does_not_change_original_anchor(self):
        original=Image.new('RGBA',(200,300));ImageDraw.Draw(original).rectangle((30,20,129,279),fill=(70,100,20,255))
        layout=tree_layout(original,(1067,1588));x0,y0,x1,y1=layout['source_box']
        self.assertEqual(layout['placement'],[round(x0*1067/200),round(y0*1588/300),round(x1*1067/200),round(y1*1588/300)])
        self.assertGreaterEqual(min(layout['model_size']),1024)
        self.assertEqual(layout['content_size'],[layout['placement'][2]-layout['placement'][0],layout['placement'][3]-layout['placement'][1]])

    def test_actual_spatial_tiles_exist_before_vae(self):
        repo=Path(__file__).resolve().parents[2]
        template=json.loads((repo/'assets/mission-hd-scene/tree-jobs/01007/workflow.api.json').read_text(encoding='utf-8'))
        original=Image.new('RGBA',(80,100),(60,100,20,255));layout=tree_layout(original,(427,529))
        graph=tree_graph(template,'reference.png',layout,'keep original','test/tree',255)
        self.assertEqual(graph['8']['class_type'],'SplitImageToTileList')
        self.assertEqual(graph['9']['inputs']['pixels'],['8',0])
        self.assertEqual(graph['8']['inputs']['image'],['33',0])
        self.assertEqual(graph['18']['class_type'],'ImageMergeTileList')
        self.assertEqual(graph['32']['inputs']['color'],0xffffff)

    def test_alpha_overlap_coverage_has_no_seams(self):
        masks=[Image.new('L',(4,4),180),Image.new('L',(4,4),180)]
        merged=merge_tile_alpha(masks,[(0,0,4,4),(2,0,6,4)],(6,4))
        self.assertTrue(np.all(merged==180))
        with self.assertRaises(ValueError):merge_tile_alpha(masks[:1],[(0,0,4,4)],(6,4))

    def test_snow_white_pixels_survive_gray_background_cutout(self):
        rgb=Image.new('RGB',(30,30),(127,127,127));ImageDraw.Draw(rgb).rectangle((8,5,21,24),fill=(245,247,250))
        mask=Image.new('L',(30,30));ImageDraw.Draw(mask).rectangle((8,5,21,24),fill=255)
        alpha=refine_new_alpha(rgb,mask,mask,127)
        self.assertEqual(alpha.getpixel((15,15)),255);self.assertEqual(alpha.getpixel((2,2)),0)

    def test_bare_and_snow_palettes_keep_every_new_alpha_byte(self):
        for kind in ['bare','snow','blossom','autumn','dry_palm']:
            source=Image.new('RGBA',(40,60),(70,70,65,255));target=Image.new('RGBA',(80,120),(105,85,65,255))
            alpha=Image.new('L',target.size,220);ImageDraw.Draw(alpha).rectangle((0,0,5,119),fill=0);target.putalpha(alpha)
            result,report=match_tree_variant_colors(source,target,kind)
            self.assertEqual(result.getchannel('A').tobytes(),alpha.tobytes());self.assertTrue(report['alpha_bit_identical'])

    def test_snow_backdrop_chroma_is_not_turned_into_gray_holes(self):
        rgb=Image.new('RGB',(30,30),(65,95,160));ImageDraw.Draw(rgb).rectangle((8,5,21,24),fill=(245,247,250))
        wrong_mask=Image.new('L',(30,30),255)
        alpha=refine_new_alpha(rgb,wrong_mask,wrong_mask,[48,80,144])
        self.assertEqual(alpha.getpixel((2,2)),0);self.assertEqual(alpha.getpixel((15,15)),255)

    def test_private_fixture_codec_roundtrip_and_native_boundary_values(self):
        decode,encode=save_codec();self.assertEqual(bytes(range(256)).translate(encode).translate(decode),bytes(range(256)))
        self.assertEqual([encode[i] for i in [0,1,22,23,46,47,112,113,125,126,213,214,221,222,244,245,254,255]],
            [0,133,154,231,254,165,230,9,21,45,132,1,8,22,44,155,164,255])

    def test_scene_fixture_uses_unblocked_source_tile_and_original_centering(self):
        import struct
        cols,rows=40,100;raw=bytes(36)+bytes(cols*rows*4)
        item=dict(map_id=742,world=[640,400],anchor=[32,100],logical=[64,160])
        score,place,world,camera,tile=select_view([item],{742:(raw,cols,rows)},(240,146))
        self.assertEqual(camera,[world[0]-240,world[1]-146])
        blocked=bytes(36)+struct.pack('<I',0xa0008000)*(cols*rows)
        with self.assertRaises(ValueError):select_view([item],{742:(blocked,cols,rows)},(240,146))

    def test_green_tinted_original_trunk_has_defined_palette_fallback(self):
        source=Image.new('RGBA',(40,60),(65,100,12,255));target=Image.new('RGBA',(80,120),(75,95,25,255))
        result,report=match_tree_variant_colors(source,target,'green')
        self.assertEqual(result.getchannel('A').tobytes(),target.getchannel('A').tobytes())
        self.assertEqual(report['kind'],'green_spatial_fallback')


if __name__=='__main__':unittest.main()
