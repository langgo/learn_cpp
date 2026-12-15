import torch

archive = torch.tensor([-2**63, 2**63 - 1024, 7, 2**63, 1.25, float("nan")],
                       dtype=torch.float64)
bound = 2**63
whole = torch.isfinite(archive) & (archive == archive.trunc())
strict_upper = True
if strict_upper:
    upper = archive < bound
else:
    upper = archive <= torch.iinfo(torch.int64).max
eligible = whole & (archive >= -bound) & upper
print("入口筛选", eligible.tolist())

# 只对独立验证通过的值调用整数转换。
safe = whole & (archive >= -bound) & (archive < bound)
print("可恢复的编号", archive[safe].to(torch.int64).tolist())
