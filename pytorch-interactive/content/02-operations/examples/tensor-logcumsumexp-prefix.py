import torch

log_weights = torch.tensor([[1000., 1000., 1000.], [-1000., -1000., -1000.]], dtype=torch.float64)
stable = True
if stable:
    prefix = torch.logcumsumexp(log_weights, dim=1)
else:
    prefix = log_weights.exp().cumsum(dim=1).log()
print("对数前缀", [[round(value, 3) for value in row] for row in prefix.tolist()])
print("有限位置", prefix.isfinite().tolist())
