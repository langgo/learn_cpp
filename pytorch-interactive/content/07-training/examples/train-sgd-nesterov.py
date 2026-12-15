import torch

p = torch.nn.Parameter(torch.tensor(2., dtype=torch.float64))
use_nesterov = True
optimizer = torch.optim.SGD([p], lr=0.1, momentum=0.9, nesterov=use_nesterov)
for index in (1, 2):
    optimizer.zero_grad()
    (p.square() / 2).backward()
    gradient = p.grad.item()
    optimizer.step()
    buffer = optimizer.state[p]["momentum_buffer"].item()
    print(index, "梯度、缓冲、参数",
          [round(v, 4) for v in (gradient, buffer, p.item())])
