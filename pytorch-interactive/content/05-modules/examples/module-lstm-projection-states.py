import torch
from torch import nn

model = nn.LSTM(1, 2, proj_size=1, bias=False, batch_first=True)
with torch.no_grad():
    for weight in model.parameters():
        weight.zero_()
    model.weight_hr_l0.fill_(1.)

samples = torch.zeros(2, 3, 1)
initial_hidden = torch.zeros(1, 2, 1)
cell_width = model.hidden_size
memory = samples.new_full((1, 2, cell_width), 2.)
result, (hidden, cell) = model(samples, (initial_hidden, memory))
print("输出、投影、记忆", tuple(result.shape), tuple(hidden.shape), tuple(cell.shape))
print("第一条输出", [round(v, 6) for v in result[0, :, 0].tolist()])
print("第一条最终记忆", cell[0, 0].tolist())
