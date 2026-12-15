import torch

source = torch.tensor([[1., 2., 9., 8.], [3., 4., 7., 6.]])
window = source[:, 1:3]
offset = 4
raw = window.view(torch.uint8)
raw[:, offset:offset + 4].zero_()

print("float32 窗口", tuple(window.shape), window.stride(), window.storage_offset())
print("字节窗口", tuple(raw.shape), raw.stride(), raw.storage_offset())
print("原表", source.tolist())
