import torch
from torch import nn
from torch.utils.data import DataLoader, TensorDataset

features = torch.arange(5, dtype=torch.float32).reshape(-1, 1)
dataset = TensorDataset(torch.arange(5), features)
training = DataLoader(dataset, batch_sampler=[[0, 1], [2, 3, 4]])
model = nn.BatchNorm1d(1)

for ids, rows in training:
    model(rows)
    print("训练成功", ids.tolist())

model.eval()
with torch.no_grad():
    for ids, rows in DataLoader(dataset, batch_size=2):
        model(rows)
        print("评估成功", ids.tolist())
