import torch
from torch import nn

model = nn.Linear(1, 1, bias=False)
existing = model.weight
optimizer = torch.optim.SGD(model.parameters(), lr=0.125)
checkpoint = {"weight": torch.tensor([[3.]])}
model.load_state_dict(checkpoint)
print("仍是原参数", model.weight is existing)

features = torch.tensor([[2.]])
predicted = model(features)
(predicted - 2).square().backward()
optimizer.step()
print("更新前后", predicted.item(), model(features).item())
