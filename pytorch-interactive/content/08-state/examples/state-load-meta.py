import warnings
import torch
from torch import nn

state = {"weight": torch.tensor([[2.0]]), "bias": torch.tensor([1.0])}
model = nn.Linear(1, 1, device="meta")

with warnings.catch_warnings(record=True) as records:
    warnings.simplefilter("always")
    result = model.load_state_dict(state, assign=True)
print("键匹配", not result.missing_keys and not result.unexpected_keys)
print("参数设备", model.weight.device.type)
print("加载有警告", bool(records))

if model.weight.is_meta:
    print("尚未装入数值")
else:
    model.eval()
    with torch.inference_mode():
        print("CPU 预测", model(torch.tensor([[2.0]])).tolist())
