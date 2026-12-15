import torch

weight = torch.tensor(2., requires_grad=True)
loss = (weight * torch.tensor([[3.]])).square()
explicit = False
try:
    if explicit:
        loss.backward(torch.ones(1))
    else:
        loss.backward()
except RuntimeError as error:
    if not explicit or "Mismatch in shape" not in str(error):
        raise
    print("向量种子被拒绝", type(error).__name__, weight.grad)
else:
    print("损失形状和元素数", tuple(loss.shape), loss.numel())
    print("梯度", weight.grad.item())
