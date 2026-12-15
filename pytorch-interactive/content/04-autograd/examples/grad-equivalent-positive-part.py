import torch

def check(operation):
    x = torch.tensor([-1.0, 0.0, 2.0], requires_grad=True)
    y = operation(x)
    y.sum().backward()
    return y.tolist(), x.grad.tolist()

def selected(x):
    return torch.where(x >= 0, x, 0)

print("ReLU", check(torch.relu))
print("按条件选择", check(selected))
print("逐项最大值", check(lambda x: torch.maximum(x, torch.zeros_like(x))))
