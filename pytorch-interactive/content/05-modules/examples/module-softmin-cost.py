import torch
from torch import nn

costs = torch.tensor([[0.5, 1., 2.]], dtype=torch.float64).log()
prefer_low_cost = True
distribute = nn.Softmin(dim=-1) if prefer_low_cost else nn.Softmax(dim=-1)
weights = distribute(costs)
print("权重", [round(w, 6) for w in weights[0].tolist()])
print("行和", round(weights.sum(dim=-1).item(), 6))
