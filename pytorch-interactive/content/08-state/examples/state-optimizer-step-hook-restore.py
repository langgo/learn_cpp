from io import BytesIO

import torch
from torch import nn


def track(parameter, audit):
    def after_step(optimizer, args, kwargs):
        audit["count"] += 1
        if audit["count"] % 2 == 0:
            audit["entries"].append((audit["count"], parameter.item()))
    return after_step


start = nn.Parameter(torch.tensor(4.))
source = torch.optim.SGD([start], lr=.25, momentum=.5)
audit = {"count": 0, "entries": []}
source.register_step_post_hook(track(start, audit))
for gradient in (2., -2., 1.):
    source.zero_grad()
    (gradient * start).backward()
    source.step()

archive = BytesIO()
torch.save({"weight": start.detach(), "optimizer": source.state_dict(), "audit": audit}, archive)
archive.seek(0)
saved = torch.load(archive, weights_only=True)
weight = nn.Parameter(saved["weight"])
restored = torch.optim.SGD([weight], lr=.25, momentum=.5)
restored.load_state_dict(saved["optimizer"])
attach_hook = True
# 状态数据已恢复。新优化器还要注册使用该审核数据的回调。
if attach_hook:
    restored.register_step_post_hook(track(weight, saved["audit"]))
(4. * weight).backward()
restored.step()

print("权重", weight.item())
print("审核", saved["audit"]["count"], saved["audit"]["entries"])
