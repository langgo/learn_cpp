import torch
from torch import nn
from torch.utils.data import DataLoader, TensorDataset

dataset = TensorDataset(torch.ones(3, 1), torch.tensor([[2.0], [2.0], [8.0]]))
loader = DataLoader(dataset, batch_size=2)
model = nn.Linear(1, 1, bias=False)
with torch.no_grad():
    model.weight.zero_()
optimizer = torch.optim.SGD(model.parameters(), lr=0.25)
criterion = nn.MSELoss()

# 这个窗口积累整个数据集，最后只更新一次。
optimizer.zero_grad(set_to_none=True)
for x, y in loader:
    mean_loss = criterion(model(x), y)
    weight = len(x) / len(dataset)
    (mean_loss * weight).backward()
    print(f"batch {len(x)} accumulated grad {model.weight.grad.item():.1f}")

optimizer.step()
print(f"after {model.weight.item():.1f}")
