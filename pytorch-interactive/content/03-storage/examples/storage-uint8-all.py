import torch

flags = torch.tensor([[1, 1], [1, 0]], dtype=torch.uint8)
use_bool = True
checked = flags.bool() if use_bool else flags
ready = torch.all(checked, dim=1)
blocked = ~ready
print("全部就绪", ready.tolist(), ready.dtype)
print("取反", blocked.tolist(), blocked.dtype)
