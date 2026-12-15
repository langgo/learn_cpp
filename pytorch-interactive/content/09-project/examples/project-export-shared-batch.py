import torch
from torch import nn

class Scale(nn.Module):
    def forward(self, data, factors):
        return data * factors

same_batch = True
batch = torch.export.Dim("batch", min=1, max=8)
if same_batch:
    shape_rules = ({0: batch}, {0: batch})
else:
    rows = torch.export.Dim("factor_rows", min=1, max=8)
    shape_rules = ({0: batch}, {0: rows})

model = Scale()
example = (torch.ones(3, 2), torch.ones(3, 1))
try:
    bundle = torch.export.export(model, example, dynamic_shapes=shape_rules)
except (ValueError, RuntimeError) as error:
    print("导出不接受独立约束", type(error).__name__)
else:
    predict = bundle.module()
    for n in (1, 5):
        data = torch.arange(n * 2).reshape(n, 2).float()
        factor = torch.arange(1, n + 1).reshape(n, 1).float()
        print("合法", n, torch.equal(predict(data, factor), model(data, factor)))
    try:
        predict(torch.ones(5, 2), torch.ones(1, 1))
    except (AssertionError, RuntimeError) as error:
        print("不等批长拒绝", type(error).__name__)
