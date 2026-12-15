import torch

x = torch.tensor(2., requires_grad=True)
value = 2 * x
seen = []
register_early = True
if register_early:
    value.register_hook(lambda grad: seen.append(grad.item()))

value.mul_(3)
if not register_early:
    value.register_hook(lambda grad: seen.append(grad.item()))

value.backward()
print("输出", value.item())
print("回调收到", seen)
print("输入梯度", x.grad.item())
