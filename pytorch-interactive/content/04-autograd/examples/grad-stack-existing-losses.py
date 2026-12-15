import torch

weight = torch.tensor([2.0, -1.0], requires_grad=True)
parts = [(weight[0] - 1).square(), (weight[1] - 2).square()]
packed = torch.stack(parts)
loss = (packed * torch.tensor([2.0, 0.5])).sum()
print(loss.item())
loss.backward()
print(weight.grad.tolist())
