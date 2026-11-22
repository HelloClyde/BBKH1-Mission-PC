"""Build navigational overviews from original map geometry and existing game artwork."""
import hashlib
import json
from pathlib import Path
import struct
from PIL import Image,ImageOps

MINIMAP_HEADER = struct.Struct('<4s10I')
BACKGROUND = (30,27,19,255)


def map_fingerprint(cells):
    """Match the native low-15-bit terrain identity; moving actors never invalidate the overview."""
    value = 2166136261
    for cell in cells:
        value = ((value ^ (cell & 0x7fff)) * 16777619) & 0xffffffff
    return value


def normalized_image(path):
    """Honor the source's magenta key and alpha without running any restoration model."""
    with Image.open(path) as image:
        result = image.convert('RGBA')
    pixels = list(result.get_flattened_data() if hasattr(result,'get_flattened_data') else result.getdata())
    result.putdata([(0,0,0,0) if r>=240 and g<32 and b>=240 else (r,g,b,a)
                    for r,g,b,a in pixels])
    return result


def compose_overview(assets, entries, entry, max_edge=512):
    """Compose true staggered neighbors and simple static bodies, then downsample once."""
    raw = (assets/entry['editable']).read_bytes()
    if len(raw)<36:
        raise ValueError('Truncated map header')
    terrain,columns,rows = struct.unpack_from('<H2xHH',raw,2)
    if not columns or not rows or len(raw)<36+columns*rows*4:
        raise ValueError('Truncated map cells')
    cells = [v[0] for v in struct.iter_unpack('<I',raw[36:36+columns*rows*4])]
    world_width,world_height = columns*32+32,rows*8+32
    if world_width*world_height>32_000_000:
        raise ValueError('Overview source exceeds memory bound')
    terrain_entry = entries[terrain];metadata = terrain_entry['image']
    tw,th = metadata['tile_width'],metadata['tile_height']
    if (tw,th)!=(64,32):
        raise ValueError('Unsupported map tile geometry')
    atlas = normalized_image(assets/terrain_entry['editable'])
    atlas_columns = metadata['width']//tw
    canvas = Image.new('RGBA',(world_width,world_height))
    tiles = {}
    for row in range(0,rows,2):
        for column in range((row//2)%2,columns,2):
            slot = cells[row*columns+column]&0x7fff
            if slot>=metadata['tile_count']:
                raise ValueError('Map frame outside original atlas')
            if slot not in tiles:
                x,y=slot%atlas_columns*tw,slot//atlas_columns*th
                tiles[slot]=atlas.crop((x,y,x+tw,y+th))
            canvas.alpha_composite(tiles[slot],(column*32,row*8))
    object_count = struct.unpack_from('<H',raw,14)[0]
    object_offset = struct.unpack_from('<I',raw,20)[0]
    if object_offset+object_count*8>len(raw):
        raise ValueError('Static objects exceed map length')
    objects=[];sprites={};descriptors={};drawn=0
    for index in range(object_count):
        column,row,descriptor,frame,flags=struct.unpack_from('<3H2B',raw,object_offset+index*8)
        record=entries.get(descriptor)
        if not record or record['type']!=4:continue
        if descriptor not in descriptors:descriptors[descriptor]=(assets/record['editable']).read_bytes()
        data=descriptors[descriptor]
        if len(data)<20:continue
        ax,ay,_,_,body=struct.unpack_from('<hh3H',data)
        body_entry=entries.get(body)
        if not body_entry or body_entry['type']!=1:continue
        info=body_entry['image']
        if frame>=info['tile_count']:continue
        if body not in sprites:sprites[body]=normalized_image(assets/body_entry['editable'])
        bw,bh=info['tile_width'],info['tile_height'];bc=info['width']//bw
        x,y=frame%bc*bw,frame//bc*bh
        sprite=sprites[body].crop((x,y,x+bw,y+bh))
        wx=column*32+((row+1)%2)*16+16;wy=row*8+8
        objects.append((wy,index,wx-ax,wy-ay,sprite))
    for _,_,x,y,sprite in sorted(objects,key=lambda item:item[:2]):
        canvas.alpha_composite(sprite,(x,y));drawn+=1
    background=Image.new('RGBA',canvas.size,BACKGROUND);background.alpha_composite(canvas)
    size=(max(1,round(world_width*max_edge/max(world_width,world_height))),
          max(1,round(world_height*max_edge/max(world_width,world_height))))
    overview=background.resize(size,Image.Resampling.LANCZOS)
    return overview,dict(map_id=entry['id'],terrain_id=terrain,columns=columns,rows=rows,
        map_hash=map_fingerprint(cells),world_width=world_width,world_height=world_height,
        width=size[0],height=size[1],static_bodies=drawn,
        map_sha256=hashlib.sha256(raw).hexdigest(),method='Original real-map ground + static bodies; no AI')


def pack_minimap(png, record, destination):
    """Bind BGRA to exact map identity and dimensions; do not alter original map resources."""
    with Image.open(png) as image:
        if image.size!=(record['width'],record['height']):
            raise ValueError('Minimap PNG size differs from its recorded geometry')
        pixels=image.convert('RGBA').tobytes('raw','BGRA')
    header=MINIMAP_HEADER.pack(b'H1MM',1,*[record[k] for k in (
        'map_id','terrain_id','columns','rows','map_hash','world_width','world_height','width','height')])
    destination=Path(destination);destination.parent.mkdir(parents=True,exist_ok=True)
    temporary=destination.with_suffix('.tmp');temporary.write_bytes(header+pixels);temporary.replace(destination)
    return dict(file=destination.name,bytes=destination.stat().st_size,
        sha256=hashlib.sha256(destination.read_bytes()).hexdigest())


def make_frame(source, destination):
    """Reuse the existing gold HUD's top corners/rails, with reflected lower corners and no lettering."""
    image=Image.open(source).convert('RGBA');width,height=696,552
    frame=Image.new('RGBA',(width,height));corner=48;rail=16
    # The complete border comes from HUD11; its item-list lines and title are excluded.
    left=image.crop((0,0,corner,corner));right=image.crop((image.width-corner,0,image.width,corner))
    for x,y,tile in [(0,0,left),(width-corner,0,right),
                     (0,height-corner,ImageOps.flip(left)),(width-corner,height-corner,ImageOps.flip(right))]:
        frame.paste(tile,(x,y))
    top=image.crop((corner,0,image.width-corner,rail)).resize((width-2*corner,rail),Image.Resampling.LANCZOS)
    frame.paste(top,(corner,0));frame.paste(ImageOps.flip(top),(corner,height-rail))
    for x,source_x in [(0,0),(width-rail,image.width-rail)]:
        side=image.crop((source_x,corner,source_x+rail,80)).resize((rail,height-2*corner),Image.Resampling.LANCZOS)
        frame.paste(side,(x,corner))
    destination=Path(destination);destination.parent.mkdir(parents=True,exist_ok=True);frame.save(destination)
    return frame
