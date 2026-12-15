import torch
from torch import nn

left = nn.Parameter(torch.tensor(1., dtype=torch.float64))
right = nn.Parameter(torch.tensor(2., dtype=torch.float64))
optimizer = torch.optim.AdamW([left, right], lr=.1, betas=(.5, .5), weight_decay=.1)
clear_to_none = True

for step in (1, 2, 3):
    optimizer.zero_grad(set_to_none=clear_to_none)
    if step == 2:
        loss = left.square()
    else:
        goal = 0. if step == 1 else right.detach().clone()
        loss = left.square() + (right - goal).square()
    loss.backward()
    optimizer.step()
    history = optimizer.state[right]
    reported_gradient = None if right.grad is None else right.grad.item()
    print(step, reported_gradient, f"{right.item():.4f}", int(history["step"].item()),
          f'{history["exp_avg"].item():.4f}', f'{history["exp_avg_sq"].item():.4f}')
