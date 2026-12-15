import torch

source = torch.tensor([[1.00390625]], dtype=torch.float32)
dest = torch.empty_like(source, dtype=torch.bfloat16)
before = dest.data_ptr()
direct_out = False

with torch.autocast("cpu", dtype=torch.bfloat16):
    ref = torch.mm(source, source)
    native = torch.mm(source, source, out=torch.empty_like(source))
    print("普通返回", ref.item(), ref.dtype)
    print("float32 out", native.item(), native.dtype)
    if direct_out:
        torch.mm(source, source, out=dest)
    else:
        dest.copy_(ref)

print("写回结果", dest.item(), dest.dtype, dest.data_ptr() == before)
