import torch

gaps = torch.tensor([[-2., 0., 1.], [0., 2., 0.]])
ties = torch.tensor([0.25, 0.5, 0.75])
result = torch.heaviside(gaps, ties)
print("恰好达标", (gaps == 0).tolist())
print("分配权重", result.tolist())
