"""Regenerate small native fixtures with explicit alpha holes and both world tile boundaries."""
from pathlib import Path
import struct
import sys
import zlib
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from mission_assets.image_pack import compress_image_asset, sparse_encode, HEADER, ENTRY

folder=Path(__file__).parent/'fixtures/image-pack'
folder.mkdir(exist_ok=True)
def pixels(w,h):
    return bytes(c for y in range(h) for x in range(w) for c in
                 (60+x%120,80+y%100,110+(x+y)%80,0 if (x//7+y//5)%9==0 else 127 if x%17==0 else 255))
def publish(name,raw,resource):
    source=folder/(name+'.raw');source.write_bytes(raw)
    compress_image_asset(source,folder/(name+'.h1ip'),resource,workers=2)
for name,resource,w,h,lw,lh in [('ui',11,37,29,37,29),('terrain',741,80,40,40,20)]:
    publish(name,struct.pack('<4s7I',b'H1TX',1,lw,lh,w,h,2,1)+pixels(w,h)*2,resource)
w,h=32,24
frame=sparse_encode(pixels(w,h));prefix=44+8+16
publish('animation',struct.pack('<4s10I',b'H1AN',1,w,h,w,h,2,1,3,1,2)+
        struct.pack('<6I',0,1,prefix,len(frame),prefix+len(frame),len(frame))+frame*2,3001)
w,h=660,540
publish('world',struct.pack('<11I',int.from_bytes(b'H1WG','little'),1,741,123,4,4,6,w,h,0,0)+pixels(w,h),741)
original=(folder/'ui.h1ip').read_bytes()
bad=bytearray(original);bad[HEADER.size+9]^=1;(folder/'bad-table.h1ip').write_bytes(bad)
bad=bytearray(original);table=bytearray(bad[32:32+3*ENTRY.size]);table[ENTRY.size+40]^=1
bad[32:32+3*ENTRY.size]=table;struct.pack_into('<I',bad,24,zlib.crc32(table));(folder/'bad-alpha.h1ip').write_bytes(bad)
bad=bytearray(original);entry=ENTRY.unpack_from(bad,32+ENTRY.size);bad[entry[2]+entry[3]-1]^=1
(folder/'bad-payload.h1ip').write_bytes(bad)
print('Wrote native image fixtures:',folder)
