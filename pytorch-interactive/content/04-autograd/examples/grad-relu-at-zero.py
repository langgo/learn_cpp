import torch

def penalty(score):
    return torch.relu(3.0 - score)

score = torch.tensor(3.0, dtype=torch.float64, requires_grad=True)
gradient, = torch.autograd.grad(penalty(score), score)
h = 0.125
numeric = (penalty(score + h) - penalty(score - h)) / (2 * h)
print("PyTorch 梯度", gradient.item())
print("中心差分", numeric.item())
