import torch
from torch import nn
from torch.utils.data import DataLoader, TensorDataset

validation = TensorDataset(torch.ones(3, 1), torch.tensor([[1.0], [1.0], [4.0]]))
loader = DataLoader(validation, batch_size=2)
model = nn.Linear(1, 1, bias=False)
with torch.no_grad():
    model.weight.zero_()


def validation_loss(model, loader):
    model.eval()
    total_loss = 0.0
    samples = 0
    with torch.no_grad():
        for x, y in loader:
            loss = nn.functional.mse_loss(model(x), y)
            batch_size = len(x)
            total_loss += loss.item() * batch_size
            samples += batch_size
            print(f"batch {batch_size} mean {loss.item():.1f}")
    if samples == 0:
        raise ValueError("validation loader is empty")
    return total_loss / samples


print(f"validation loss {validation_loss(model, loader):.1f}")
