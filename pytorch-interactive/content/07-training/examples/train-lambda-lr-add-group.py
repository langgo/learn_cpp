import torch

head = torch.tensor(0., requires_grad=True)
body = torch.tensor(0.)
pre_register = True
groups = [{"params": [head], "lr": 0.5}]
if pre_register:
    groups.append({"params": [body], "lr": 0.25})
optimizer = torch.optim.SGD(groups)
schedule = torch.optim.lr_scheduler.LambdaLR(optimizer, lambda step: 0.5**step)

for update in (1, 2):
    if update == 2:
        body.requires_grad_(True)
        if not pre_register:
            optimizer.add_param_group({"params": [body], "lr": 0.125})
    optimizer.zero_grad()
    (head + body).backward()
    optimizer.step()
    print("更新后", update, head.item(), body.item())
    schedule.step()
    print("下一次的学习率", [group["lr"] for group in optimizer.param_groups])
