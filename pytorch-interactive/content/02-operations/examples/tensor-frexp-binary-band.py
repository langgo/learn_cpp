import torch

zero = torch.tensor(0.0, dtype=torch.float32)
one = torch.ones_like(zero)
eight = torch.tensor(8.0, dtype=zero.dtype)
x = torch.stack((torch.nextafter(eight, zero), eight, -eight, zero,
                 torch.nextafter(zero, one)))

valid = x != 0
_, exponent = torch.frexp(x.abs())
use_log = False
power = x.abs().log2().floor().to(torch.int32) if use_log else exponent - 1
band = torch.where(valid, power, -999)
rounded = x.abs().log2().floor()[valid]

print("valid", valid.tolist())
print("band", band.tolist())
print("log2_floor_on_valid", rounded.tolist())
