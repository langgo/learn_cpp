import torch
from torch import nn

rnn = nn.RNN(1, 1, nonlinearity="relu", bias=False, batch_first=True)
cell = nn.RNNCell(1, 1, nonlinearity="relu", bias=False)
with torch.no_grad():
    rnn.weight_ih_l0.fill_(1)
    rnn.weight_hh_l0.fill_(1)
    cell.weight_ih.copy_(rnn.weight_ih_l0)
    cell.weight_hh.copy_(rnn.weight_hh_l0)

readings = torch.tensor([[[2.], [3.]], [[7.], [1.]]])
h = torch.zeros_like(readings[:, 0])
restart = torch.tensor([[True], [False]])
h = cell(readings[:, 0], h)
use_reset = True
before_second = torch.where(restart, 0., h) if use_reset else h
h = cell(readings[:, 1], before_second)
print("第二个时刻", h.flatten().tolist())
