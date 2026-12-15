import torch

ids = torch.tensor([16777216, 16777217], dtype=torch.int64)
features = torch.tensor([[1.0], [2.0]], dtype=torch.float32)
combined = torch.cat((ids[:, None], features), dim=1)
recovered = combined[:, 0].to(torch.int64)
print("拼表类型", combined.dtype)
print("还原键", recovered.tolist())

scores = (2 * features + 1).flatten()
print("按原 ID 回填", dict(zip(ids.tolist(), scores.tolist())))
