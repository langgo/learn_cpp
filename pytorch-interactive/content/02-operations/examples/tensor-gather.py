import torch

scores = torch.tensor([[10, 20, 30], [40, 50, 60]])
chosen = torch.tensor([[2], [0]], dtype=torch.int64)
values = scores.gather(1, chosen)
print(tuple(values.shape))
print(values.tolist())
