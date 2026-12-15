import torch

first = torch.tensor(8., requires_grad=True)
second = torch.tensor(8., requires_grad=True)
optimizer = torch.optim.SGD([
    {"params": [first], "lr": 0.5},
    {"params": [second], "lr": 0.25},
], lr=1.0)
optimizer.defaults["lr"] = 2.0
rate = [group["lr"] for group in optimizer.param_groups]
(2 * first + 2 * second).backward()
optimizer.step()
print(rate)
print(first.item(), second.item())
