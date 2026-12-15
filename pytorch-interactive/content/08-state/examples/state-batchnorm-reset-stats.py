import torch
from torch import nn

saved = nn.BatchNorm1d(1, momentum=None)
with torch.no_grad():
    saved.weight.fill_(3.)
    saved.bias.fill_(-4.)
    saved(torch.tensor([[7.], [11.]]))

current = nn.BatchNorm1d(1, momentum=None)
current.load_state_dict(saved.state_dict())
print("旧统计", current.running_mean.item(), current.running_var.item(), current.num_batches_tracked.item())

# 只重置来自训练批次的运行统计。
current.reset_running_stats()
print("重置后", current.running_mean.item(), current.running_var.item(), current.num_batches_tracked.item())
with torch.no_grad():
    current(torch.tensor([[1.], [5.]]))
print("新统计", current.running_mean.item(), current.running_var.item(), current.num_batches_tracked.item())
print("仿射参数", current.weight.item(), current.bias.item())
