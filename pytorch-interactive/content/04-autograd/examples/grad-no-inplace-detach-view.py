import torch

x = torch.tensor([2., 3.], requires_grad=True)
score = 2 * x
first = score[:1]
inplace = False
fixed = first.detach_() if inplace else first.detach()
loss = fixed.sum() + score[1:].sum()
loss.backward()
print("损失", loss.item())
print("是否求导", fixed.requires_grad, score.requires_grad)
print("输入梯度", x.grad.tolist())
