import torch
from torch import nn

model = nn.Linear(2, 1)
with torch.no_grad():
    model.bias.zero_()
checkpoint = {"weight": torch.tensor([[2.0, 3.0]]), "old_bias": torch.tensor([1.0])}

try:
    result = model.load_state_dict(checkpoint, strict=False)
except RuntimeError as error:
    print(error)
else:
    print("缺少的键:", result.missing_keys)
    print("多出的键:", result.unexpected_keys)
    print("加载后的权重:", model.weight.tolist())
    print("加载后的偏置:", model.bias.tolist())
