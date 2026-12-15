import math

import torch
from torch import nn

log_rate = torch.tensor([0., math.log(2.), 0.], dtype=torch.float64, requires_grad=True)
hours = torch.tensor([1., 2., 4.], dtype=torch.float64)
counts = torch.tensor([0., 1., 4.], dtype=torch.float64)
add_report_term = True
# log(mu) = log(rate) + log(hours)，目标 counts 仍是告警总数。
log_total = log_rate + hours.log()
loss = nn.PoissonNLLLoss(log_input=True, full=add_report_term, reduction="none")
report = loss(log_total, counts)
report.sum().backward()
print("逐站损失", [round(value, 6) for value in report.tolist()])
print("对对数速率的梯度", log_rate.grad.tolist())
