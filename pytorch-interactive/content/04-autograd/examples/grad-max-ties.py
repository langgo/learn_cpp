import torch

scores = torch.tensor([[2., 2., -1.], [1., 3., 3.]], requires_grad=True)
highest = scores.max(dim=1).values
highest.sum().backward()
print(highest.tolist())
print(scores.grad.tolist())
