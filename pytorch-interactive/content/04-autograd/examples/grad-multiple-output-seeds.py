import torch

x = torch.tensor([2., 3.], requires_grad=True)
summary = x.sum()
per_row = x.square()
weights = torch.tensor([0., 0.5])
wrong_rank = False
try:
    torch.autograd.backward(
        (per_row, summary), (torch.tensor(0.5) if wrong_rank else weights, None))
except RuntimeError as error:
    if not wrong_rank or "Mismatch in shape" not in str(error):
        raise
    print("向量种子形状被拒绝", type(error).__name__)
else:
    print("梯度", x.grad.tolist())
