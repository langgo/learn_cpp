from io import BytesIO

import torch
from torch import nn

old = nn.Parameter(torch.tensor(10., dtype=torch.float64))
source = torch.optim.Adam([old], lr=.5, betas=(0., .5), eps=1e-12)
(4 * old).backward()
source.step()

archive = BytesIO()
torch.save({"weight": old.detach(), "optimizer": source.state_dict()}, archive)
archive.seek(0)
loaded = torch.load(archive, weights_only=True)
current = nn.Parameter(loaded["weight"])
optim = torch.optim.Adam([current], amsgrad=True)
optim.load_state_dict(loaded["optimizer"])
print("旧档的组开关", optim.param_groups[0]["amsgrad"])
optim.param_groups[0]["amsgrad"] = True

initialize_max = True
info = optim.state[current]
# 迁移合同用已有二阶矩作为恢复后 AMSGrad 的初始最大值。
if initialize_max:
    info["max_exp_avg_sq"] = info["exp_avg_sq"].clone()
(0.5 * current).backward()
optim.step()
print(f"参数 {current.item():.4f}")
print("当前及最大二阶矩", info["exp_avg_sq"].item(), info["max_exp_avg_sq"].item())
