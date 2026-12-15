import torch

handle = torch.tensor([20, 30])
cached = handle
previous = handle[:]
source = torch.arange(12).reshape(3, 4)
incoming = source[:, 1::2]
keep_object = True

# set_ 在原对象上更新存储、偏移、形状和步长。
if keep_object:
    handle.set_(incoming)
else:
    handle = incoming

handle[1, 0] = 77
previous[0] = 99
print("指向同一对象", cached is handle)
print("缓存的形状、跨距、偏移", tuple(cached.shape), cached.stride(), cached.storage_offset())
print("新表和原窗口", source.tolist(), previous.tolist())
