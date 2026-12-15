import torch
from torch.nn import functional as F
from torch.utils.checkpoint import checkpoint

def noisy(x):
    return F.dropout(x, p=0.5, training=True)

torch.manual_seed(0)
x = torch.ones(8, requires_grad=True)
result = checkpoint(noisy, x, use_reentrant=False, preserve_rng_state=True)
result.sum().backward()
print("保留位数", int((result != 0).sum()))
print("梯度与这次前向逐项相同", torch.equal(result, x.grad))
