from copy import deepcopy

import torch
from torch import nn

layer = nn.Linear(1, 1, bias=False)
with torch.no_grad():
    layer.weight.zero_()
optimizer = torch.optim.SGD(layer.parameters(), lr=0.25)
sample = torch.ones(1, 1)
best_loss = float("inf")
best_state = None
patience = 2
misses = 0

for epoch in range(1, 6):
    layer.train()
    optimizer.zero_grad()
    training_loss = (layer(sample) - 4).square().mean()
    training_loss.backward()
    optimizer.step()

    layer.eval()
    with torch.no_grad():
        validation_loss = (layer(sample) - 2).square().mean().item()
    print("轮次与验证损失", epoch, validation_loss)
    if validation_loss < best_loss:
        best_loss = validation_loss
        best_state = deepcopy(layer.state_dict())
        misses = 0
    else:
        misses += 1
        if misses == patience:
            break

print("停止时权重", layer.weight.item())
layer.load_state_dict(best_state)
print("恢复最佳权重", layer.weight.item())
