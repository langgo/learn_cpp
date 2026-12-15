import torch

root = torch.arange(7)

def for_export(x):
    if x.is_contiguous() and x.storage_offset() == 0:
        return x
    return x.new_empty(x.shape).copy_(x)

for item in (root, root[2:5], root[::2]):
    packed = for_export(item)
    print("输入 连续 偏移", item.is_contiguous(), item.storage_offset())
    print("结果 偏移 值", packed.storage_offset(), packed.tolist())
    print("存储复用", item.untyped_storage() is packed.untyped_storage())
