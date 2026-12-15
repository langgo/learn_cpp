from io import BytesIO

import torch
from torch import nn

p = nn.Parameter(torch.tensor(1.))
q = nn.Parameter(torch.tensor(2.))
old = torch.optim.SGD([q, p], lr=0.5, momentum=0.5)
old.state[q]["momentum_buffer"] = torch.tensor(4.)
old.state[p]["momentum_buffer"] = torch.tensor(2.)
archive = BytesIO()
torch.save({"optimizer": old.state_dict(), "names": ["q", "p"]}, archive)
archive.seek(0)
saved = torch.load(archive, weights_only=True, map_location="cpu")
target = torch.optim.SGD([{"params": [p], "lr": 0.1},
                          {"params": [q], "lr": 0.2}], momentum=0.5)
remap = True
incoming = saved["optimizer"]
if remap:
    old_slots = incoming["param_groups"][0]["params"]
    by_name = {name: incoming["state"][slot] for name, slot in zip(saved["names"], old_slots)}
    incoming = target.state_dict()
    for name, group in zip(("p", "q"), incoming["param_groups"]):
        incoming["state"][group["params"][0]] = by_name[name]
try:
    target.load_state_dict(incoming)
except ValueError as error:
    if remap or "number of parameter groups" not in str(error):
        raise
    print("旧档组数不符", type(error).__name__)
else:
    (p + q).backward()
    target.step()
    print("学习率", [group["lr"] for group in target.param_groups])
    print("动量", [target.state[x]["momentum_buffer"].item() for x in (p, q)])
    print("参数", [round(x.item(), 4) for x in (p, q)])
