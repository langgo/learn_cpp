from copy import deepcopy
from io import BytesIO
import torch
from torch import nn

def create():
    return nn.BatchNorm1d(1, affine=False, momentum=None)

model = create()
with torch.no_grad():
    for readings in ([[1.0], [3.0]], [[5.0], [7.0]]):
        model(torch.tensor(readings))

checkpoint = deepcopy(model.state_dict())
legacy = {key: value.clone() for key, value in checkpoint.items()
          if key != "num_batches_tracked"}
stream = BytesIO()
torch.save(legacy, stream)
stream.seek(0)
restored = create()
restored.load_state_dict(torch.load(stream, weights_only=True, map_location="cpu"), strict=True)
print("加载后的均值与计数", restored.running_mean.item(), restored.num_batches_tracked.item())

# 旧档外的训练记录确认已经处理了两批。
restored.num_batches_tracked.fill_(2)
with torch.no_grad():
    model(torch.tensor([[11.0], [13.0]]))
    restored(torch.tensor([[11.0], [13.0]]))
print("新均值", round(model.running_mean.item(), 6), round(restored.running_mean.item(), 6))
