import torch
from torch import nn

freeze_gain = True
gain = torch.tensor(2.)
if freeze_gain:
    gain = nn.Parameter(gain, requires_grad=False)

parts = nn.ParameterList([gain, nn.Parameter(torch.tensor(1.))])
print("状态键", list(parts.state_dict()))
optimizer = torch.optim.SGD(parts.parameters(), lr=.125)
score = parts[0] * 3 + parts[1]
(0.5 * score.square()).backward()
print("评分", score.item(), "增益梯度", parts[0].grad)
optimizer.step()
print("增益与偏置", [item.item() for item in parts])
