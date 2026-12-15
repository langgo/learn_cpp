import torch

score = torch.tensor([-4., -2., 0., 3., 7.], requires_grad=True)
lower = torch.tensor(-2., requires_grad=True)
upper = torch.tensor(3., requires_grad=True)
priority_to_score = True
below = score < lower
above = score > upper

# 只有严格超出边界的分数才沿边界的路径求导。
if priority_to_score:
    capped = torch.where(below, lower, torch.where(above, upper, score))
else:
    capped = torch.clamp(score, min=lower, max=upper)

loss = (capped * torch.tensor([1., 2., 3., 4., 5.])).sum()
loss.backward()
print("严格界外", below.tolist(), above.tolist())
print("限幅值", capped.tolist())
print("分数梯度", score.grad.tolist())
print("上下界梯度", lower.grad.item(), upper.grad.item())
