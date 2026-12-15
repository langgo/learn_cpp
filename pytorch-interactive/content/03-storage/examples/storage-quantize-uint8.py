import torch

x = torch.tensor([-0.1, 0.25, 0.5, 0.75, 1.1], dtype=torch.float64)
scaled = x * 255
encoded = scaled.round().clamp(0, 255).to(torch.uint8)
decoded = encoded.to(torch.float64) / 255
valid = (x >= 0) & (x <= 1)

print("编码", encoded.tolist(), encoded.element_size())
print("中点舍入", torch.tensor([126.5, 127.5]).round().tolist())
print("区间内直接转换", scaled[valid].to(torch.uint8).tolist())
print("区间内符合误差上限", bool(((decoded[valid] - x[valid]).abs() <= 0.5 / 255 + 1e-12).all()))
