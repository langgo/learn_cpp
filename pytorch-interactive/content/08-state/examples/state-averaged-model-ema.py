from io import BytesIO

import torch
from torch import nn
from torch.optim.swa_utils import AveragedModel

def create(weight, decay):
    def ema(previous, live, count):
        return decay * previous + (1 - decay) * live

    return AveragedModel(weight, avg_fn=ema if decay is not None else None)

live = nn.Linear(1, 1, bias=False)
old = create(live, 0.75)
with torch.no_grad():
    for value in (2., 6.):
        live.weight.fill_(value)
        old.update_parameters(live)

stream = BytesIO()
torch.save({"values": old.state_dict(), "decay": 0.75}, stream)
stream.seek(0)
state = torch.load(stream, map_location="cpu", weights_only=True)
restored = create(live, state["decay"])
restored.load_state_dict(state["values"])
print("恢复", restored.module.weight.item(), restored.n_averaged.item())

with torch.no_grad():
    live.weight.fill_(10.)
    restored.update_parameters(live)
print("下一步", round(restored.module.weight.item(), 6), restored.n_averaged.item())
