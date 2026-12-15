import torch
from torch import nn

old = nn.Sequential(nn.Linear(2, 3), nn.Linear(3, 2))
new = nn.Sequential(nn.Linear(2, 3), nn.Linear(3, 4))
checkpoint = old.state_dict()
encoder_weights = {key: value for key, value in checkpoint.items() if key.startswith("0.")}
result = new.load_state_dict(encoder_weights, strict=False)
print(result.missing_keys)
print(result.unexpected_keys)
print(tuple(new(torch.zeros((1, 2))).shape))
