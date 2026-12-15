import torch
from torch import nn

saved = {"weight": torch.tensor([[3., 4.], [0., 0.]])}
keep_finite = True
g = saved["weight"].norm(dim=1, keepdim=True)
safe = torch.tensor([[1., 0.]]).expand_as(saved["weight"])
v = torch.where(g == 0, safe, saved["weight"]) if keep_finite else saved["weight"]
layer = nn.utils.parametrizations.weight_norm(nn.Linear(2, 2, bias=False), dim=0)
layer.load_state_dict({"parametrizations.weight.original0": g,
                       "parametrizations.weight.original1": v})
x = torch.tensor([[2., 1.], [-1., 2.]])
print("原始两份状态", g.tolist(), v.tolist())
print("有效权重、全有限", layer.weight.tolist(), torch.isfinite(layer.weight).all().item())
print("分数", layer(x).tolist())
