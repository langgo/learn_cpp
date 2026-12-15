import torch
from torch import nn

cell = nn.GRUCell(1, 1)
with torch.no_grad():
    for parameter in cell.parameters():
        parameter.fill_(0.2)
hidden = torch.zeros(1, 1)
truncate = True
for current in (1., 2.):
    cell.zero_grad(set_to_none=True)
    if truncate:
        hidden = hidden.detach()
    hidden = cell(torch.tensor([[current]]), hidden)
    print("下一段隐藏值", round(hidden.item(), 6))
    try:
        hidden.sum().backward()
    except RuntimeError as error:
        if "second time" not in str(error):
            raise
        print("前段计算图已释放")
    else:
        print("本段反传完成")
