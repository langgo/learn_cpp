from copy import deepcopy
from io import BytesIO

import torch

source = torch.nn.Parameter(torch.tensor(4.))
original = torch.optim.SGD([source], lr=.125, momentum=.5)
source.grad = torch.tensor(1.)
original.step()
stream = BytesIO()
torch.save(original.state_dict(), stream)
stream.seek(0)
state = torch.load(stream, map_location="cpu", weights_only=True)

a = torch.nn.Parameter(source.detach().clone())
b = torch.nn.Parameter(source.detach().clone())
first = torch.optim.SGD([a], lr=.125, momentum=.5)
second = torch.optim.SGD([b], lr=.125, momentum=.5)
separate = True
for optimizer in (first, second):
    optimizer.load_state_dict(deepcopy(state) if separate else state)
buffer_a = first.state[a]["momentum_buffer"]
buffer_b = second.state[b]["momentum_buffer"]
print("动量共享", buffer_a.data_ptr() == buffer_b.data_ptr())
print("B 的旧动量", buffer_b.item())
a.grad = torch.tensor(2.)
first.step()
print("B 只在 A 步进后", b.item(), buffer_b.item())
