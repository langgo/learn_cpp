from io import BytesIO

import torch
from torch import nn


class Standardize(nn.Module):
    def __init__(self, mean, scale):
        super().__init__()
        self.register_buffer("mean", torch.tensor(mean))
        self.register_buffer("scale", torch.tensor(scale))

    def forward(self, readings):
        return (readings - self.mean) / self.scale


# 均值和缩放系数已在训练集上算好。
trained = nn.Sequential(Standardize(10.0, 2.0), nn.Linear(1, 1, bias=False))
with torch.no_grad():
    trained[1].weight.fill_(3.0)

archive = BytesIO()
torch.save(trained.state_dict(), archive)
archive.seek(0)
checkpoint = torch.load(archive, map_location="cpu", weights_only=True)

restored = nn.Sequential(Standardize(0.0, 1.0), nn.Linear(1, 1, bias=False))
restored.load_state_dict(checkpoint)
restored.eval()
with torch.inference_mode():
    prediction = restored(torch.tensor([[14.0]]))

print("保存的状态:", list(checkpoint))
print("恢复的均值:", restored[0].mean.item())
print("对原始读数的预测:", prediction.item())
