import torch

source = torch.tensor([1000., 449., -1000., -0., 0., 1.125, float("inf"),
                       -float("inf"), float("nan")])
mask_before_clamp = True
# 从原值识别缺测。夹值结果中的无穷已经落入有限范围。
bounded = source.clamp(-448., 448.)
finite = torch.isfinite(source if mask_before_clamp else bounded)
marked = torch.where(finite, bounded, float("nan"))
quantized = marked.to(torch.float8_e4m3fn)
wire = quantized.view(torch.uint8).clone()
wire[~finite] = 0x7f

decoded = wire.view(torch.float8_e4m3fn).float()
print("报文字节", " ".join(f"{value:02x}" for value in wire.tolist()))
print("解码", decoded.tolist())
print("零符号", decoded[3:5].signbit().tolist())
