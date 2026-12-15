import torch
from torch import nn
from torch.utils.data import DataLoader, TensorDataset

dataset = TensorDataset(torch.ones(5, 1), torch.full((5, 1), 2.0))
loader = DataLoader(dataset, batch_size=2)
model = nn.Linear(1, 1, bias=False)
with torch.no_grad():
    model.weight.zero_()
optimizer = torch.optim.SGD(model.parameters(), lr=0.25)
criterion = nn.MSELoss()

epochs = 2
updates = 0
for epoch in range(epochs):
    model.train()
    for x, y in loader:
        optimizer.zero_grad(set_to_none=True)
        loss = criterion(model(x), y)
        loss.backward()
        optimizer.step()
        updates += 1
    print(f"epoch {epoch + 1} weight {model.weight.item():.3f}")

assert updates == epochs * len(loader)
assert abs(model.weight.item() - 2.0) < 0.3
print("updates", updates)
