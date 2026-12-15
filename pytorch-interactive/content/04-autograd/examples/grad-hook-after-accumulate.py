import torch

x = torch.tensor(1., requires_grad=True)
incoming, accumulated = [], []
x.register_hook(lambda value: incoming.append(value.item()))
x.register_post_accumulate_grad_hook(lambda leaf: accumulated.append(leaf.grad.item()))
store_first = False
if store_first:
    (2 * x).backward()
else:
    print("函数式梯度", torch.autograd.grad(2 * x, x)[0].item())
print("第一步梯度槽", x.grad.item() if x.grad is not None else None)

(3 * x).backward()
(5 * x).backward()
print("输入梯度", incoming)
print("累计值", accumulated)
