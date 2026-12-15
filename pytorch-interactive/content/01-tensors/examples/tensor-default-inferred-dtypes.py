import torch

saved = torch.get_default_dtype()
before = torch.tensor([1.], dtype=saved)
requested = torch.float64
try:
    torch.set_default_dtype(requested)
    float_sample = torch.tensor([1.])
    complex_sample = torch.tensor([1. + 2.j])
    integers = torch.tensor([1])
    print("推断类型", float_sample.dtype, complex_sample.dtype, integers.dtype)
finally:
    torch.set_default_dtype(saved)
print("原张量和当前默认", before.dtype, torch.get_default_dtype())
