import torch

readings = torch.tensor([[0., 4., 8.], [12., 16., 20.]])
q = torch.tensor([0.25, 0.75])
# 沿时刻求分位，保留长度为 1 的时刻轴。
result = torch.quantile(readings, q, dim=1, keepdim=True)
print("原形状", tuple(result.shape))
report = result[..., 0].movedim(0, -1)
print("每个探头的两个分位", report.tolist())
