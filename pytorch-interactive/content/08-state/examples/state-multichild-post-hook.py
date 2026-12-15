import torch
from torch import nn

model = nn.Module()
model.gain = nn.Module()
model.reference = nn.Module()
model.gain.register_buffer("value", torch.tensor([1.]))
model.reference.register_buffer("value", torch.tensor([1.]))
model.register_buffer("limit", torch.ones(1), persistent=False)
monitor = model.limit[:]
use_parent_hook = True


def refresh(module, incompatible):
    # 保持已交付的 limit 视图继续读到当前值。
    model.limit.copy_(model.gain.value * model.reference.value)


owner = model if use_parent_hook else model.gain
owner.register_load_state_dict_post_hook(refresh)
for gain, reference in ((2., 3.), (5., 7.)):
    model.load_state_dict({"gain.value": torch.tensor([gain]),
                           "reference.value": torch.tensor([reference])}, strict=True)
    print("新档与门槛", gain, reference, monitor.item())
