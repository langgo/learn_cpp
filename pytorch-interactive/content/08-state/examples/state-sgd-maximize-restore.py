import io

import torch
from torch import nn

weight = nn.Parameter(torch.tensor(1.))
optimizer = torch.optim.SGD([weight], lr=.125, momentum=.5, maximize=True)
(-(weight - 3).square()).backward()
optimizer.step()
stream = io.BytesIO()
torch.save({"weight": weight.detach(), "optim": optimizer.state_dict()}, stream)
stream.seek(0)
state = torch.load(stream, weights_only=True)

restored = nn.Parameter(state["weight"].clone())
next_step = torch.optim.SGD([restored], lr=.125, momentum=.5, maximize=False)
next_step.load_state_dict(state["optim"])
group = next_step.param_groups[0]
print("加载后", group["maximize"], next_step.state[restored]["momentum_buffer"].item())

adapt_direction = True
if adapt_direction:
    group["maximize"] = False
(restored - 3).square().backward()
next_step.step()
print("续步权重", restored.item())
