import torch

weight = torch.tensor(1., dtype=torch.float64, requires_grad=True)
optimizer = torch.optim.SGD([weight], lr=0.1)
schedule = torch.optim.lr_scheduler.CosineAnnealingLR(optimizer, T_max=3, eta_min=0.02)
stop_at_floor = True
used = []
for update in range(1, 6):
    used.append(round(optimizer.param_groups[0]["lr"], 3))
    optimizer.zero_grad()
    weight.abs().backward()
    optimizer.step()
    if not stop_at_floor or update <= 3:
        schedule.step()

print("每步实际学习率", used)
print("最后权重", round(weight.item(), 3))
