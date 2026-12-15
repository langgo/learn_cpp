import torch

p = torch.tensor(0., requires_grad=True)
opt = torch.optim.SGD([p], lr=0.08)
cooldown = 1
scheduler = torch.optim.lr_scheduler.ReduceLROnPlateau(
    opt, patience=0, cooldown=cooldown, factor=0.5)
result = []
for validation in (1., 1., 1., 1., 1.):
    scheduler.step(validation)
    result.append(round(opt.param_groups[0]["lr"], 6))
print("给下一轮使用", result)
