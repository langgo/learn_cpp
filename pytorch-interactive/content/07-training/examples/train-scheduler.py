import torch
from torch import nn

weight = nn.Parameter(torch.tensor(0.0))
optimizer = torch.optim.SGD([weight], lr=0.25)
scheduler = torch.optim.lr_scheduler.StepLR(optimizer, step_size=1, gamma=0.5)

for epoch in range(3):
    current_lr = optimizer.param_groups[0]["lr"]
    for _ in range(2):
        optimizer.zero_grad(set_to_none=True)
        loss = (weight - 2).square()
        loss.backward()
        optimizer.step()
    scheduler.step()
    next_lr = scheduler.get_last_lr()[0]
    print(f"epoch {epoch + 1} lr {current_lr:.4f} -> {next_lr:.4f}")
