import torch

mask = torch.zeros((16, 16), dtype=torch.bool)
active = 8
mask.flatten()[:active] = True
coords = mask.nonzero()
print("掩码", tuple(mask.shape), mask.numel() * mask.element_size())
print("坐标", tuple(coords.shape), coords.dtype, coords.numel() * coords.element_size())

restored = torch.zeros_like(mask)
restored[coords[:, 0], coords[:, 1]] = True
print("坐标复原", torch.equal(restored, mask))
