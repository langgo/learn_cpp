import torch

weight = torch.nn.Parameter(torch.tensor(0., dtype=torch.float64))
optimizer = torch.optim.SGD([weight], lr=0.01, momentum=0.9)
cycle = True
schedule = torch.optim.lr_scheduler.OneCycleLR(
    optimizer, max_lr=0.1, total_steps=4, pct_start=0.5,
    div_factor=10, final_div_factor=10, base_momentum=0.8,
    max_momentum=0.95, cycle_momentum=cycle,
)

for index in range(4):
    group = optimizer.param_groups[0]
    weight.grad = torch.ones_like(weight)
    optimizer.step()
    print(index + 1, round(group["lr"], 4), round(group["momentum"], 3),
          round(weight.item(), 6))
    schedule.step()
