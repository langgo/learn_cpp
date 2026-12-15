import torch
from torch import nn
from torch.utils.data import DataLoader, TensorDataset


def make_targets(features):
    return 2 * features[:, :1] - features[:, 1:] + 1


train_x = torch.tensor([
    [1.0, 1.0], [1.0, -1.0], [-1.0, 1.0], [-1.0, -1.0],
    [2.0, 0.0], [-2.0, 0.0], [0.0, 2.0], [0.0, -2.0],
])
valid_x = torch.tensor([[2.0, 1.0], [-1.0, -2.0], [0.0, 0.0]])
loader = DataLoader(TensorDataset(train_x, make_targets(train_x)), batch_size=4)
valid_y = make_targets(valid_x)

torch.manual_seed(7)
model = nn.Linear(2, 1)
loss_fn = nn.MSELoss()
optimizer = torch.optim.SGD(model.parameters(), lr=0.1)


def evaluate():
    model.eval()
    with torch.no_grad():
        return loss_fn(model(valid_x), valid_y).item()


initial_mse = evaluate()
model.train()
for _ in range(30):
    for xb, yb in loader:
        optimizer.zero_grad()
        loss = loss_fn(model(xb), yb)
        loss.backward()
        optimizer.step()

final_mse = evaluate()
print("验证损失下降", final_mse < initial_mse)
print("验证 MSE 达标", final_mse < 0.001)
