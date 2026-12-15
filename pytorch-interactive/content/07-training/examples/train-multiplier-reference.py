import torch

weight = torch.nn.Parameter(torch.tensor(8.))
opt = torch.optim.SGD([weight], lr=.5)
by_current = True
make = torch.optim.lr_scheduler.MultiplicativeLR if by_current else torch.optim.lr_scheduler.LambdaLR
schedule = make(opt, lambda step: 1.0 if step == 0 else 0.5)
for step in range(3):
    lr = opt.param_groups[0]["lr"]
    opt.zero_grad()
    (0.5 * weight.square()).backward()
    opt.step()
    schedule.step()
    print(step + 1, "实际学习率", lr, "新权重", weight.item())
