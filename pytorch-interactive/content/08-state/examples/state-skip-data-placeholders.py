from contextlib import nullcontext
from io import BytesIO

import torch
from torch import nn

trained = nn.Linear(2, 1, bias=False)
with torch.no_grad():
    trained.weight.copy_(torch.tensor([[2., 3.]]))

reserve_storage = False
archive = BytesIO()
# skip_data 为存储留位置，当前保存时不写实际权重字节。
with (torch.serialization.skip_data() if reserve_storage else nullcontext()):
    torch.save(trained.state_dict(), archive)
archive.seek(0)
restored = nn.Linear(2, 1, bias=False)
report = restored.load_state_dict(torch.load(archive, weights_only=True), strict=True)
probe = restored(torch.tensor([[2., 1.]]))
print("严格检查通过", not report.missing_keys and not report.unexpected_keys)
print("权重和探针", restored.weight.tolist(), probe.item())
