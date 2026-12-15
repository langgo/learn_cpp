import torch

def measure(offset):
    raw = torch.tensor([-2.0, -0.5, 0.25, 2.0], requires_grad=True)
    clipped = raw.clamp(-1, 1)
    objective = (clipped - offset).square().sum()
    gradient, = torch.autograd.grad(objective, raw)
    print(clipped.tolist(), gradient.tolist())

measure(0.0)
measure(0.5)
