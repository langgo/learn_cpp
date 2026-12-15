import torch

data = torch.tensor([1.5, 7e40, -7e40, float("inf"), float("nan")], dtype=torch.float64)
limit = torch.finfo(torch.float32).max
overflow = data.isfinite() & (data.abs() > limit)
saturate = True
result = torch.where(overflow, data.clamp(-limit, limit), data) if saturate else data
print("有限值超界", overflow.tolist())
print("导出后仍有限", result.float().isfinite().tolist())
print("导出", result.float().tolist())
