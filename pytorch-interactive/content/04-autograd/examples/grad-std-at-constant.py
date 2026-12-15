import torch

x = torch.tensor([2., 2.], requires_grad=True)
centered = x - x.mean()
std = x.std(correction=0)
score = centered / (std + 0.5)
score[0].backward()
print("前向", score.tolist())
print("梯度", x.grad.tolist())
