import io

import torch
from torch import nn


def make_opt(params, misgrouped=False):
    a, b, c = params
    first, second = ([a, b], [c]) if misgrouped else ([a], [b, c])
    return torch.optim.SGD([{"params": first, "lr": .5},
                            {"params": second, "lr": .25}], momentum=.5)


def step(params, optimizer):
    optimizer.zero_grad()
    sum(params).backward()
    optimizer.step()


source = nn.ParameterList([nn.Parameter(torch.tensor(10.)) for _ in range(3)])
original = make_opt(source)
step(source, original)
archive = io.BytesIO()
torch.save({"model": source.state_dict(), "optim": original.state_dict()}, archive)
archive.seek(0)
state = torch.load(archive, weights_only=True)

dest = nn.ParameterList([nn.Parameter(torch.tensor(0.)) for _ in range(3)])
dest.load_state_dict(state["model"])
misgrouped = False
restored = make_opt(dest, misgrouped)
restored.load_state_dict(state["optim"])
step(dest, restored)
print("学习率", [group["lr"] for group in restored.param_groups])
print("继续一步", [param.item() for param in dest])
