import torch

values = torch.tensor([5, 7])
locations = torch.tensor([0, 3])
change_operator = True
settings = (
    torch.are_deterministic_algorithms_enabled(),
    torch.is_deterministic_algorithms_warn_only_enabled(),
)

try:
    torch.use_deterministic_algorithms(True)
    out = torch.zeros(4, dtype=values.dtype)
    if change_operator:
        out.scatter_(0, locations, values)
    else:
        out.put_(locations, values)
    print("严格模式结果", out.tolist())
finally:
    torch.use_deterministic_algorithms(settings[0], warn_only=settings[1])

print("原设置已恢复", (
    torch.are_deterministic_algorithms_enabled(),
    torch.is_deterministic_algorithms_warn_only_enabled(),
) == settings)
