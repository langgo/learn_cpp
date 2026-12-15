import torch
from torch.autograd.graph import allow_mutation_on_saved_tensors

samples = torch.tensor([2., 3., 5.])
gain = torch.tensor(2., requires_grad=True)
write_owner = True

# 两次前向与反传都留在同一个保存张量作用域。
with allow_mutation_on_saved_tensors():
    old = (samples * gain).square().sum() / 2
    if write_owner:
        samples.add_(torch.tensor([0., 2., 2.]))
    else:
        samples[1:].add_(2.)
    new = (samples * gain).square().sum() / 2
    (old_grad,) = torch.autograd.grad(old, gain)
    (new_grad,) = torch.autograd.grad(new, gain)

print("旧版分数与梯度", old.item(), old_grad.item())
print("新版分数与梯度", new.item(), new_grad.item())
print("读数", samples.tolist())
