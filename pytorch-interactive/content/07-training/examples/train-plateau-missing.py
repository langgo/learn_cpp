import torch

parameter = torch.nn.Parameter(torch.tensor(0.))
optimizer = torch.optim.SGD([parameter], lr=.25)
scheduler = torch.optim.lr_scheduler.ReduceLROnPlateau(
    optimizer, mode="min", patience=1, factor=.5,
)
pass_missing = False
used = []
after = []
for metric in (1., None, 1., 1.):
    used.append(optimizer.param_groups[0]["lr"])
    optimizer.zero_grad()
    (parameter - 1.).square().backward()
    optimizer.step()
    if metric is not None or pass_missing:
        scheduler.step(float("nan") if metric is None else metric)
    after.append(optimizer.param_groups[0]["lr"])
print("训练用学习率", used)
print("验证后学习率", after)
print("最终参数", parameter.item())
