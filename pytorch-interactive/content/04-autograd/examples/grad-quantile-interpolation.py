import torch

scores = torch.tensor([9., 2., 0., 2.], dtype=torch.float64, requires_grad=True)
method = "linear"
median = torch.quantile(scores, 0.5, interpolation=method)
(-median).backward()
print("中位数", median.item())
print("原位置梯度", scores.grad.tolist())
