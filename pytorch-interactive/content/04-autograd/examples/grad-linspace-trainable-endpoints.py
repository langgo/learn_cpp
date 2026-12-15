import torch

low = torch.tensor(1., requires_grad=True)
high = torch.tensor(5., requires_grad=True)
link_endpoints = False
if link_endpoints:
    fraction = torch.linspace(0., 1., 3)
    points = torch.lerp(low, high, fraction)
else:
    points = torch.linspace(low, high, 3, requires_grad=True)
points.retain_grad()
points.sum().backward()
print("采样点", points.tolist(), "叶子", points.is_leaf)
print("采样点梯度", points.grad.tolist())
print("端点梯度", [None if end.grad is None else end.grad.item() for end in (low, high)])
