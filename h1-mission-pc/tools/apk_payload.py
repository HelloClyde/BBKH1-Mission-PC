"""Seek a ZIP_STORED APK asset without allocating a complete gigabyte-sized resource ZIP."""
import io
import struct
import zipfile

class StoredMember(io.RawIOBase):
    def __init__(self,path,member):
        super().__init__()
        if member.compress_type!=zipfile.ZIP_STORED or member.compress_size!=member.file_size:
            raise ValueError('Large bootstrap ZIP must be an uncompressed APK member')
        self.source=open(path,'rb');self.source.seek(member.header_offset)
        header=self.source.read(30)
        if len(header)!=30 or header[:4]!=b'PK\x03\x04':self.source.close();raise ValueError('Invalid APK local header')
        name,extra=struct.unpack_from('<HH',header,26)
        self.base=member.header_offset+30+name+extra;self.size=member.file_size;self.position=0
        self.source.seek(0,2)
        if self.base+self.size>self.source.tell():self.source.close();raise ValueError('Truncated APK asset')
        self.source.seek(self.base)
    def readable(self):return True
    def seekable(self):return True
    def tell(self):return self.position
    def seek(self,offset,whence=0):
        target=offset if whence==0 else self.position+offset if whence==1 else self.size+offset if whence==2 else -1
        if not 0<=target<=self.size:raise ValueError('APK asset seek out of bounds')
        self.source.seek(self.base+target);self.position=target;return target
    def read(self,size=-1):
        data=self.source.read(self.size-self.position if size is None or size<0 else min(size,self.size-self.position))
        self.position+=len(data);return data
    def readinto(self,buffer):
        data=self.read(len(buffer));buffer[:len(data)]=data;return len(data)
    def close(self):
        if hasattr(self,'source'):self.source.close()
        super().close()
