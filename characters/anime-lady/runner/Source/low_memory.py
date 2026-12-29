"""Optional reader for the local, trusted Qwen model with Transformers 4.x.
Avoids a single large Windows memory mapping. Process-local only.
"""
import torch,json
import transformers.modeling_utils as mu

class Tensor:
    def __init__(self,reader,descriptor):
        self.reader=reader
        self.d=descriptor
    def get_dtype(self): return self.d['dtype']
    def get_shape(self): return self.d['shape']
    def __getitem__(self,key):
        a,b=self.d['data_offsets']
        self.reader.f.seek(self.reader.start+a)
        buf=bytearray(b-a)
        if self.reader.f.readinto(buf)!=len(buf):
            raise IOError('Truncated tensor')
        dtype=mu.str_to_torch_dtype[self.get_dtype()]
        return torch.frombuffer(buf,dtype=dtype).reshape(self.get_shape())[key]

class Reader:
    def __init__(self,file,*args,**kw):
        self.f=open(file,'rb')
        n=int.from_bytes(self.f.read(8),'little')
        self.start=n+8
        self.data=json.loads(self.f.read(n))
        self.meta=self.data.pop('__metadata__',None)
    def __enter__(self): return self
    def __exit__(self,*args): self.f.close()
    def keys(self): return self.data.keys()
    def metadata(self): return self.meta
    def get_slice(self,key): return Tensor(self,self.data[key])
    def get_tensor(self,key): return self.get_slice(key)[...]
