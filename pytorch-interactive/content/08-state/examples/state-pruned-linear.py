import torch
from torch import nn
from torch.nn.utils import prune

source = nn.Linear(3, 1, bias=False)
with torch.no_grad():
    source.weight.copy_(torch.tensor([[2., 3., 4.]]))
prune.custom_from_mask(source, "weight", torch.tensor([[1., 0., 1.]]))
state = source.state_dict()
print("剪枝档", sorted(state))

resume = True
target = nn.Linear(3, 1, bias=False)
if resume:
    prune.identity(target, "weight")
    target.load_state_dict(state)
    watched = target.weight_orig
else:
    target.load_state_dict({"weight": state["weight_orig"] * state["weight_mask"]})
    watched = target.weight

prediction = target(torch.ones(1, 3)).sum()
prediction.backward()
print("前向", prediction.item())
print("受训练的梯度", watched.grad.tolist())
