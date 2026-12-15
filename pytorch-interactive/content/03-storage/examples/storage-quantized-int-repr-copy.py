import warnings
import torch

with warnings.catch_warnings(record=True) as messages:
    warnings.simplefilter("always")
    old = torch.quantize_per_tensor(torch.tensor([-1., 0., -1.5]), 0.25, 8, torch.quint8)
    codes = old.int_repr()
    edit = True
    if edit:
        codes[0] = 12
    restored = (codes.int() - old.q_zero_point()).float() * old.q_scale()
    revised = torch.quantize_per_tensor(restored, old.q_scale(), old.q_zero_point(), old.dtype)
print("码值类型", codes.dtype)
print("旧码、新码", old.int_repr().tolist(), revised.int_repr().tolist())
print("旧值、新值", old.dequantize().tolist(), revised.dequantize().tolist())
print("旧接口弃用提示", any("deprecated" in str(item.message) for item in messages))
