import torch
from torch import nn

weight = nn.Parameter(torch.tensor(0.0))
optimizer = torch.optim.SGD([weight], lr=0.25)
target = torch.tensor(2.0)

optimizer.zero_grad(set_to_none=True)
loss = (weight - target).square()
if torch.isfinite(loss).item():
    loss.backward()
    optimizer.step()
    with torch.no_grad():
        new_loss = (weight - target).square()
    assert torch.isfinite(new_loss).item()
    assert new_loss.item() < loss.item()
    print("updated")
else:
    print("skipped non-finite loss")

print(f"weight {weight.item():.1f}")
print("grad missing", weight.grad is None)
