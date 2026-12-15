import torch

weight = torch.tensor(1., dtype=torch.float64, requires_grad=True)
optimizer = torch.optim.SGD([weight], lr=0.12)
schedule = torch.optim.lr_scheduler.LambdaLR(optimizer, lambda step: min((step + 1) / 3, 1))
used = []
for _ in range(4):
    optimizer.zero_grad()
    weight.backward()
    used.append(optimizer.param_groups[0]["lr"])
    optimizer.step()
    schedule.step()

print([round(rate, 2) for rate in used])
print(round(weight.item(), 2))
