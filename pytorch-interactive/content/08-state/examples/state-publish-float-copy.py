from copy import deepcopy

import torch
from torch import nn

train = nn.Linear(1, 1, dtype=torch.float64)
with torch.no_grad():
    train.weight.fill_(1.0 + 2.0 ** -30)
    train.bias.fill_(-1.0)

step = torch.optim.SGD(train.parameters(), lr=0.125)
publish = deepcopy(train).float()
state = deepcopy(publish.state_dict())
restored = nn.Linear(1, 1)
restored.load_state_dict(state)
print("发布对象就是训练对象", publish is train)
print("两份精度", train.weight.dtype, restored.weight.dtype)

inputs = torch.ones((1, 1), dtype=train.weight.dtype)
before = train(inputs)
print("训练与发布预测", before.item(), restored(inputs.float()).item())
before.sum().backward()
step.step()
print("更新后训练与发布预测", train(inputs).item(), restored(inputs.float()).item())
