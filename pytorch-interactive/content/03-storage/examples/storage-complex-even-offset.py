import torch

samples = torch.arange(9, dtype=torch.float32)
even_start = samples[2:6].reshape(2, 2)
odd_start = samples[1:5].reshape(2, 2)
allow_copy = True

print("偏移与连续", [(x.storage_offset(), x.is_contiguous()) for x in (even_start, odd_start)])
first = torch.view_as_complex(even_start)
# contiguous 可能复用原来的连续切片。clone 才拿到从零开始的新存储。
source = odd_start.clone() if allow_copy else odd_start.contiguous()
try:
    second = torch.view_as_complex(source)
except RuntimeError as error:
    print("起点未对齐", "offset" in str(error))
else:
    first.imag[0] = 20.
    second.imag[1] = 40.
    print("采集区", samples.tolist())
    print("独立段", torch.view_as_real(second).tolist())
