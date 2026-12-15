import torch

weight = torch.zeros((), requires_grad=True)
opt = torch.optim.SGD([weight], lr=0.2)
warmup = torch.optim.lr_scheduler.LinearLR(opt, start_factor=0.5, total_iters=2)
decay = torch.optim.lr_scheduler.ExponentialLR(opt, gamma=0.5)
separate = True
if separate:
    phases = torch.optim.lr_scheduler.SequentialLR(opt, [warmup, decay], milestones=[2])

used = []
for _ in range(5):
    used.append(round(opt.param_groups[0]["lr"], 6))
    opt.zero_grad()
    weight.backward()
    opt.step()
    if separate:
        phases.step()
    else:
        warmup.step()
        decay.step()

print("五次实际学习率", used)
print("参数值", round(weight.item(), 6))
