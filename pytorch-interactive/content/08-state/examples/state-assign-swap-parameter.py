import torch
from torch import nn

model = nn.Linear(1, 1, bias=False, dtype=torch.float32)
original = model.weight
optimizer = torch.optim.SGD(model.parameters(), lr=.25)
checkpoint = {"weight": torch.tensor([[2.]], dtype=torch.float64)}
enable_swap = True
previous = torch.__future__.get_swap_module_params_on_conversion()
try:
    # 交换参数内部内容，继续沿用已引用的 Python 参数对象。
    torch.__future__.set_swap_module_params_on_conversion(enable_swap)
    model.load_state_dict(checkpoint, strict=True, assign=True)
finally:
    torch.__future__.set_swap_module_params_on_conversion(previous)

result = model(torch.tensor([[1.]], dtype=model.weight.dtype)).sum()
result.backward()
print("旧参数没有梯度", original.grad is None)
optimizer.step()
print("原参数身份和 dtype", model.weight is original, model.weight.dtype)
print("一步后权重", model.weight.item())
