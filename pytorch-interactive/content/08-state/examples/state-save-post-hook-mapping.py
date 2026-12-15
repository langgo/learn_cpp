from io import BytesIO

import torch
from torch import nn

training = nn.Sequential(nn.Linear(2,1,bias=False))
with torch.no_grad():
    training[0].weight.copy_(torch.tensor([[-3.,2.]]))

return_new_mapping = False
def export_hook(_module, data, prefix, _metadata):
    name = prefix + "weight"
    if return_new_mapping:
        changed = data.copy()
        changed[name] = changed[name].clamp_min(0)
        return changed
    data[name] = data[name].clamp_min(0)

handle = training[0].register_state_dict_post_hook(export_hook)
try:
    artifact = training.state_dict()
finally:
    handle.remove()

stream = BytesIO()
torch.save(artifact,stream)
stream.seek(0)
released = nn.Sequential(nn.Linear(2,1,bias=False))
released.load_state_dict(torch.load(stream,weights_only=True),strict=True)
print("发布档", released[0].weight.tolist())
print("训练权重", training[0].weight.tolist())
print("撤钩后档案", training.state_dict()["0.weight"].tolist())
