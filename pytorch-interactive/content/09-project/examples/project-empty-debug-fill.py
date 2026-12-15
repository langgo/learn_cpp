import torch

enabled = torch.are_deterministic_algorithms_enabled()
warn_only = torch.is_deterministic_algorithms_warn_only_enabled()
old_fill = torch.utils.deterministic.fill_uninitialized_memory
allocate = torch.empty
try:
    torch.use_deterministic_algorithms(True)
    torch.utils.deterministic.fill_uninitialized_memory = True
    workspace = allocate((2, 3))
    workspace[0] = torch.tensor([2., 4., 6.])
    workspace[1, :2] = torch.tensor([8., 10.])
    print("非有限位置", (~workspace.isfinite()).nonzero().tolist())
finally:
    torch.utils.deterministic.fill_uninitialized_memory = old_fill
    torch.use_deterministic_algorithms(enabled, warn_only=warn_only)
restored = (
    torch.are_deterministic_algorithms_enabled() == enabled,
    torch.is_deterministic_algorithms_warn_only_enabled() == warn_only,
    torch.utils.deterministic.fill_uninitialized_memory == old_fill,
)
print("开关恢复", all(restored))
