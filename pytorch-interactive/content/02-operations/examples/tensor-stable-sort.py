import torch

scores = torch.tensor([[4, 9, 9, 0], [7, 7, 2, 7]])
order = torch.argsort(scores, dim=1, descending=True, stable=True)
top_ids = order[:, :2]
print(top_ids.tolist())
print(scores.gather(1, top_ids).tolist())
