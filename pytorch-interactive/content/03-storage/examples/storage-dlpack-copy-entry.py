import torch

first = torch.tensor([1., 2.])
second = torch.tensor([3., 4.])
object_copy = torch.from_dlpack(first, copy=True)
raw_results = []
for requested in (True, False):
    raw = torch.utils.dlpack.to_dlpack(second)
    try:
        torch.from_dlpack(raw, copy=requested)
    except AssertionError:
        raw_results.append((requested, False))
    else:
        raw_results.append((requested, True))

# 旧插件可继续用胶囊交接。入表后再决定是否复制。
raw_tensor = torch.from_dlpack(torch.utils.dlpack.to_dlpack(second))
copy_after_import = True
legacy_work = raw_tensor.clone() if copy_after_import else raw_tensor
object_copy[0] = 0.
legacy_work[0] = 0.
print("胶囊传入 copy 的结果", raw_results)
print("两份工作区", object_copy.tolist(), legacy_work.tolist())
print("两份源读数", first.tolist(), second.tolist())
