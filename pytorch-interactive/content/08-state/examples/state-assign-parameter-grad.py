import torch
from torch import nn

source = nn.Linear(1, 1, bias=False, dtype=torch.float64)
nn.init.constant_(source.weight, 3.)
target = nn.Linear(1, 1, bias=False).requires_grad_(False)

# 保留原 Parameter 作为加载来源，便于检查对象身份与标志。
state = source.state_dict(keep_vars=True)
assign = False
target.load_state_dict(state, assign=assign)
print("同一对象", target.weight is state["weight"])
print("来源与目标求导", source.weight.requires_grad, target.weight.requires_grad)
print("目标类型和权重", target.weight.dtype, target.weight.item())
