import torch

source = torch.tensor([[10, 20], [30, 40], [50, 60]])
window = source.T
replacement = torch.tensor([70, 80, 90])
make_copy = True
if make_copy:
    preview = torch.select_scatter(window, replacement, dim=0, index=1)
else:
    window.select(0, 1).copy_(replacement)
    preview = window
replacement[0] = 999
print("改预览前的源", source.tolist())
preview[0, 0] = 111
print("改预览后的源", source.tolist())
print("预览", preview.tolist())
