import torch

mid = 1 + 2**-11
samples = torch.tensor([mid + 2**-25, mid - 2**-25, mid], dtype=torch.float64)
go_through_single = False
middle = samples.float() if go_through_single else samples
result = middle.half()

print("float32 中间值", samples.float().tolist())
print("归档读数", result.tolist())
print("区别于直接舍入", result.ne(samples.half()).tolist())
