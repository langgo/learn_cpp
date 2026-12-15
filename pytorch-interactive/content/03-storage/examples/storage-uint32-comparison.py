import torch

counter = torch.tensor([3, 4_000_000_000], dtype=torch.uint32)
print("原始计数", counter.tolist())
try:
    counter > 100
except NotImplementedError as error:
    print("直接比较", type(error).__name__)

working = counter.to(torch.int64)
print("工作计数", working.dtype, working.tolist())
print("高于阈值", (working > 100).tolist())
