import torch
from torch import nn

a = nn.Parameter(torch.tensor(0.0))
b = nn.Parameter(torch.tensor(0.0))
optimizer = torch.optim.SGD([a, b], lr=0.25)

optimizer.zero_grad(set_to_none=True)
loss = 3 * a + 4 * b
loss.backward()
print(f"before {a.grad.item():.1f} {b.grad.item():.1f}")

max_norm = 2.5
old_norm = nn.utils.clip_grad_norm_([a, b], max_norm, error_if_nonfinite=True)
print(f"original norm {old_norm.item():.1f}")
print(f"after {a.grad.item():.1f} {b.grad.item():.1f}")
new_norm = torch.linalg.vector_norm(torch.stack([a.grad, b.grad]))
assert new_norm.item() <= max_norm + 1e-6

optimizer.step()
print(f"parameters {a.item():.3f} {b.item():.3f}")
