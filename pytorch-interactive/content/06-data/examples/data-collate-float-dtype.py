import torch
from torch import nn
from torch.utils.data import DataLoader

samples = [{"feature": 1.25, "label": 0}, {"feature": 2.5, "label": 1}]
batch = next(iter(DataLoader(samples, batch_size=2)))
print("原批次类型", batch["feature"].dtype, batch["label"].dtype)

layer = nn.Linear(1, 1, bias=False, dtype=torch.float32)
with torch.no_grad():
    layer.weight.fill_(2)
features = batch["feature"].to(layer.weight.dtype).unsqueeze(1)
print("预测", layer(features).detach().flatten().tolist())
print("标签", batch["label"].tolist())
