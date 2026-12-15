import torch

offset = torch.tensor([9007199254740995, -9007199254740995])
use_float = False
source = offset.double() if use_float else offset
blocks = torch.div(source, 4, rounding_mode="trunc").long()

print("块数", blocks.tolist())
print("从原始整数求余量", (offset - blocks * 4).tolist())
