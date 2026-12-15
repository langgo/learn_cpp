import torch

source = torch.arange(6)
windows = source.unfold(0, 3, 2).clone()
print(windows.tolist())
windows[0, 2] = 90
print(windows.tolist())
windows[1, 0] = 80
print(windows.tolist(), source.tolist())
