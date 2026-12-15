import torch
from torch.autograd.graph import register_multi_grad_hook

gain = torch.tensor(1., requires_grad=True)
offset = torch.tensor(2., requires_grad=True)
unused = torch.tensor(3., requires_grad=True)
mode = "all"

def observe(grads):
    if isinstance(grads, list):
        values = [None if grad is None else grad.item() for grad in grads]
        print("本次按注册顺序", values)
    else:
        print("先收到的单个梯度", grads.item())


watch = (offset, unused, gain)
handle = register_multi_grad_hook(watch, observe, mode=mode)
try:
    (2 * gain + 3 * offset).backward(inputs=(gain,))
finally:
    handle.remove()
print("是否累计", [param.grad is not None for param in watch])
