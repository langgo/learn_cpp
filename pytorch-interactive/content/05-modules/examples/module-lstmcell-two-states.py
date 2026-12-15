import torch
from torch import nn

cell = nn.LSTMCell(1, 1)
with torch.no_grad():
    for parameter in cell.parameters():
        parameter.zero_()

x = torch.zeros(2, 1)
h = torch.zeros_like(x)
c = torch.tensor([[2.], [0.]])
restore_cell = True
next_h, next_c = cell(x, (h, c if restore_cell else torch.zeros_like(c)))
print("新细胞状态", next_c.flatten().tolist())
print("新隐藏状态", [round(v, 6) for v in next_h.flatten().tolist()])
