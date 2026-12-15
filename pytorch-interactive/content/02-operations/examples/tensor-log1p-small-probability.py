import torch

trials = torch.tensor([0., 2., 1e8, 3.])
probability = torch.tensor([1., 0.5, 1e-8, 1.])
stable = True
per_trial = torch.log1p(-probability) if stable else (1 - probability).log()
result = torch.where(trials == 0, 0., trials * per_trial)
print("逐批对数概率", [round(x, 6) for x in result.tolist()])
print("直接计算的小概率补数", (1 - probability[2]).item())
