import io

import torch
from torch import nn


def objects(value):
    weight = nn.Parameter(torch.tensor(value))
    optimizer = torch.optim.SGD([weight], lr=.125, momentum=.75)
    schedule = torch.optim.lr_scheduler.CyclicLR(
        optimizer, base_lr=.125, max_lr=.375, step_size_up=2,
        base_momentum=.5, max_momentum=.75,
    )
    return weight, optimizer, schedule


original, old_optimizer, old_schedule = objects(1.)
(2 * original).backward()
old_optimizer.step()
old_schedule.step()
memory = io.BytesIO()
torch.save({"weight":original.detach(), "optim":old_optimizer.state_dict(),
            "schedule":old_schedule.state_dict()}, memory)
memory.seek(0)
saved = torch.load(memory, weights_only=True)

weight, optimizer, schedule = objects(saved["weight"].item())
schedule.load_state_dict(saved["schedule"])
restore_full_group = True
if restore_full_group:
    optimizer.load_state_dict(saved["optim"])
else:
    optimizer.param_groups[0]["lr"] = saved["optim"]["param_groups"][0]["lr"]
    slot, = saved["optim"]["state"].values()
    optimizer.state[weight]["momentum_buffer"] = slot["momentum_buffer"].clone()
group = optimizer.param_groups[0]
print("学习率、当前系数和缓冲", group["lr"], group["momentum"],
      optimizer.state[weight]["momentum_buffer"].item())
weight.backward()
optimizer.step()
print("下一步权重", weight.item())
