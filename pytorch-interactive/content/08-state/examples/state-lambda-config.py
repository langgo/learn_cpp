from copy import deepcopy
import torch

def build(period):
    parameter = torch.nn.Parameter(torch.tensor(0.0))
    optimizer = torch.optim.SGD([parameter], lr=0.1)
    scheduler = torch.optim.lr_scheduler.LambdaLR(optimizer, lambda n: 0.5 ** (n // period))
    return parameter, optimizer, scheduler

def advance(run):
    parameter, optimizer, scheduler = run
    optimizer.zero_grad()
    (2 * parameter).backward()
    optimizer.step()
    scheduler.step()
    return optimizer.param_groups[0]["lr"]

ongoing = build(2)
print("恢复点学习率", advance(ongoing))
checkpoint = deepcopy({
    "optimizer": ongoing[1].state_dict(),
    "scheduler": ongoing[2].state_dict(),
    "period": 2,
})

resumed = build(checkpoint["period"])
resumed[2].load_state_dict(checkpoint["scheduler"])
resumed[1].load_state_dict(checkpoint["optimizer"])
print("恢复后看到的学习率", resumed[1].param_groups[0]["lr"])
print("下一步", advance(ongoing), advance(resumed))
