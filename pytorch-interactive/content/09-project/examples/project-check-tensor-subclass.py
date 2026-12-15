import torch
from torch import nn

expected = torch.tensor([3.])
use_parameter = False
with torch.no_grad():
    scores = nn.Parameter(torch.tensor([3.])) if use_parameter else torch.tensor([3.])

torch.testing.assert_close(scores, expected)
print("数值与默认属性通过")
try:
    torch.testing.assert_close(scores, expected, allow_subclasses=False)
except TypeError as error:
    if "No comparison pair" not in str(error):
        raise
    print("具体类型不通过")
else:
    print("具体类型通过")
print("需要梯度", scores.requires_grad)
