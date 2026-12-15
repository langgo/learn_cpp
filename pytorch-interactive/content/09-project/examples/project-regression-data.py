import torch
from torch.utils.data import DataLoader, TensorDataset

train_x = torch.tensor([
    [1.0, 1.0], [1.0, -1.0], [-1.0, 1.0], [-1.0, -1.0],
    [2.0, 0.0], [-2.0, 0.0], [0.0, 2.0], [0.0, -2.0],
])
valid_x = torch.tensor([[2.0, 1.0], [-1.0, -2.0], [0.0, 0.0]])


def make_targets(features):
    return 2 * features[:, :1] - features[:, 1:] + 1


train = TensorDataset(train_x, make_targets(train_x))
valid_y = make_targets(valid_x)
loader = DataLoader(train, batch_size=4, shuffle=False)

for xb, yb in loader:
    print("训练批", tuple(xb.shape), tuple(yb.shape))
print("验证目标", valid_y.flatten().tolist())
