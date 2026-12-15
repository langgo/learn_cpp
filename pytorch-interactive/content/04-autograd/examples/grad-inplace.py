import torch

x = torch.tensor(3., requires_grad=True)
loss = x * x
with torch.no_grad():
    preview = x + 1

loss.backward()
print(preview.item(), x.grad.item())
