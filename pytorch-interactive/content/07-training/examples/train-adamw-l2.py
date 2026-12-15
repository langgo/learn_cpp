import torch
from torch import nn

def measure(use_adamw, steps):
    weight = nn.Parameter(torch.tensor(2.0, dtype=torch.float64))
    options = {"lr": 0.1, "betas": (0.5, 0.5)}
    if use_adamw:
        optimizer = torch.optim.AdamW([weight], weight_decay=0.1, **options)
    else:
        optimizer = torch.optim.Adam([weight], weight_decay=0.0, **options)
    for _ in range(steps):
        optimizer.zero_grad()
        loss = 0.5 * (weight - 1).square()
        if not use_adamw:
            loss = loss + 0.05 * weight.square()
        loss.backward()
        optimizer.step()
        average = optimizer.state[weight]["exp_avg"]
        print(round(weight.item(), 6), round(average.item(), 6))

measure(False, 2)
measure(True, 2)
