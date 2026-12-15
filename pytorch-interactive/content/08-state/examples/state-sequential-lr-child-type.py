import warnings
from copy import deepcopy

import torch
from torch import nn
from torch.optim.lr_scheduler import ExponentialLR, LinearLR, SequentialLR, StepLR


def build(use_exponential):
    parameter = nn.Parameter(torch.tensor(0.))
    optimizer = torch.optim.SGD([parameter], lr=.8)
    startup = LinearLR(optimizer, start_factor=.5, end_factor=1., total_iters=2)
    late = ExponentialLR(optimizer, gamma=.5) if use_exponential else StepLR(optimizer, 2, gamma=.5)
    return parameter, optimizer, SequentialLR(optimizer, [startup, late], milestones=[2])


def train(parameter, optimizer, sequence):
    rate = optimizer.param_groups[0]["lr"]
    optimizer.zero_grad()
    parameter.backward()
    optimizer.step()
    sequence.step()
    return round(rate, 3), round(parameter.item(), 3)


with warnings.catch_warnings():
    warnings.filterwarnings("ignore", message=r"The epoch parameter in `scheduler.step\(\)` was not necessary.*",
                            category=UserWarning)
    source, source_optimizer, source_schedule = build(True)
    train(source, source_optimizer, source_schedule)
    archive = deepcopy((source.detach(), source_optimizer.state_dict(), source_schedule.state_dict()))
    continuous = [train(source, source_optimizer, source_schedule) for _ in range(3)]

    use_correct_type = True
    target, target_optimizer, target_schedule = build(use_correct_type)
    with torch.no_grad():
        target.copy_(archive[0])
    # 按构造出的子规则装入其位置对应的状态。
    target_schedule.load_state_dict(archive[2])
    target_optimizer.load_state_dict(archive[1])
    resumed = [train(target, target_optimizer, target_schedule) for _ in range(3)]

print("基线", continuous)
print("恢复", resumed)
