import torch
from torch import nn
from torch.func import functional_call
from torch.nn.utils.parametrize import register_parametrization


class Square(nn.Module):
    def forward(self, value):
        return value.square()


model = nn.Linear(1, 1, bias=False)
with torch.no_grad():
    model.weight.fill_(2.)
register_parametrization(model, "weight", Square())
x = torch.tensor([[2.]])
key = "parametrizations.weight.original"
print("原分数", model(x).item())
try:
    result = functional_call(model, {key: torch.tensor([[-3.]])}, (x,))
except RuntimeError as error:
    if key != "weight" or "right_inverse" not in str(error):
        raise
    print("有效属性诊断", type(error).__name__)
else:
    print("候选分数", result.item())
print("当前分数", model(x).item())
