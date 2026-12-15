import torch

x = torch.tensor([float("nan"), 0.0, float("nan"), 7.0, float("nan")])
position = torch.arange(x.numel())
available = ~x.isnan()
marks = torch.where(available, position, -1)
source = marks.cummax(dim=0).values
chosen = x.gather(0, source.clamp_min(0))
filled = torch.where(source >= 0, chosen, float("nan"))
print("来源", source.tolist())
print("读数", filled.tolist())
