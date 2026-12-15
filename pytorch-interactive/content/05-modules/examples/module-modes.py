import torch
from torch import nn

model = nn.Dropout(p=1.0)
x = torch.ones(3, requires_grad=True)

model.train()
train_y = model(x) + 0
print(model.training, train_y.tolist(), train_y.requires_grad)

model.eval()
eval_y = model(x) + 0
print(model.training, eval_y.tolist(), eval_y.requires_grad)

with torch.no_grad():
    quiet_y = model(x) + 0
print(model.training, quiet_y.tolist(), quiet_y.requires_grad)
