import torch

x = torch.tensor([1., 2., 3., 4.], requires_grad=True)
working_copy = True
work = x.clone() if working_copy else x
work[::2].mul_(3)
loss = (work * torch.tensor([2., -1., 4., 1.])).sum()
loss.backward()
print("原始与更新", x.tolist(), work.tolist())
print("损失与梯度", loss.item(), x.grad.tolist())
