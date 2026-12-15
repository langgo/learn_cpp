import torch

p = torch.tensor(0., requires_grad=True)
opt = torch.optim.SGD([p], lr=0.2)
schedule = torch.optim.lr_scheduler.CosineAnnealingWarmRestarts(opt, T_0=1)
advance_by_samples = True
seen = 0
used = []
for batch, size in enumerate((4, 2), start=1):
    used.append(round(opt.param_groups[0]["lr"], 6))
    opt.zero_grad()
    p.backward()
    opt.step()
    seen += size
    schedule.step(seen / 6 if advance_by_samples else batch / 2)
print("实际学习率", used)
print("本轮更新和下一轮学习率", round(p.item(), 6), opt.param_groups[0]["lr"])
