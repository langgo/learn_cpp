import torch

weight = torch.arange(6.).reshape(2, 3).T.requires_grad_()
slopes = torch.tensor([[1., 2.], [3., 4.], [5., 6.]])
functional, = torch.autograd.grad((weight * slopes).sum(), weight)
print("参数、函数梯度、槽未写", weight.stride(), functional.stride(), weight.grad is None)

(weight * slopes).sum().backward()
previous = weight.grad
print("首次槽", previous.stride(), previous.tolist())

reuse = True
# 保留或释放梯度槽。两路下一次反传的梯度值一致。
if reuse:
    previous.zero_()
else:
    weight.grad = None
(weight * slopes).sum().backward()
print("同一槽", weight.grad is previous, weight.grad.stride(), weight.grad.tolist())
