import torch
from torch import nn

checkpoint = {"weight": torch.tensor([[2.0, 3.0]])}
model = nn.Linear(2, 1, bias=False)
print("权重形状:", tuple(checkpoint["weight"].shape), tuple(model.weight.shape))

try:
    model.load_state_dict(checkpoint, strict=False)
except RuntimeError as error:
    print(error)
else:
    print("加载后的权重:", model.weight.tolist())
