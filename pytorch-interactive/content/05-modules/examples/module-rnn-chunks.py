import torch
from torch import nn

rnn = nn.RNN(1, 1, bias=False, nonlinearity="relu", batch_first=True)
with torch.no_grad():
    rnn.weight_ih_l0.fill_(1)
    rnn.weight_hh_l0.fill_(1)

stream = torch.tensor([[[1.0], [2.0], [3.0], [4.0]]])
with torch.no_grad():
    whole, _ = rnn(stream)
    first, h_last = rnn(stream[:, :2])
    second, _ = rnn(stream[:, 2:], h_last)
print("整段", whole.flatten().tolist())
print("状态形状", tuple(h_last.shape))
print("分块", torch.cat((first, second), dim=1).flatten().tolist())
