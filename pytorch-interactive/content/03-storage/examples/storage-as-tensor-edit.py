import torch

source_is_float = True
source = torch.tensor([2, 4], dtype=torch.float64 if source_is_float else torch.int64)
editable = torch.as_tensor(source, dtype=torch.float64, device="cpu")
editable[0] = 9

print("编辑结果", editable.tolist(), editable.dtype)
print("调用方的张量", source.tolist(), source.dtype)
print("同一个对象", source is editable)
