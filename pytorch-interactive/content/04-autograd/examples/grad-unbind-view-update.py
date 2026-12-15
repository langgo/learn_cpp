import torch

weight = torch.tensor([1., 2.], requires_grad=True)
left, right = (2 * weight).unbind()
change_in_place = False
if change_in_place:
    left.add_(1)
else:
    left = left + 1

loss = left.square() + right.square()
loss.backward()
print("损失", loss.item())
print("梯度", weight.grad.tolist())
