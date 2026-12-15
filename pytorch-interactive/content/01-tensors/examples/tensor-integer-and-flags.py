import torch

checked = torch.tensor([2, 0, 1, 4, 3])
approved = torch.tensor([1, 1, 0, 8, 1])
convert_before = True
if convert_before:
    keep = (checked != 0) & (approved != 0)
else:
    keep = (checked & approved).bool()
print("通过条件", keep.tolist())
print("行号", torch.arange(checked.numel())[keep].tolist())
