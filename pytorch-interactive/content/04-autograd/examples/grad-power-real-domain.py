import torch

x = torch.tensor([-3., 2.], dtype=torch.float64, requires_grad=True)
p = torch.tensor(2., dtype=torch.float64, requires_grad=True)
score = x.abs().pow(p).sum()
score.backward()
print("值", score.item())
print("底数梯度", x.grad.tolist())
print("指数梯度", round(p.grad.item(), 6))
