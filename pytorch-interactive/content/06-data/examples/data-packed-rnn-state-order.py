import torch
from torch import nn
from torch.nn.utils.rnn import pack_padded_sequence

identifiers = [17, 42, 23]
lengths = [1, 3, 2]
signals = torch.tensor([[[2.], [0.], [0.]], [[3.], [4.], [5.]], [[1.], [6.], [0.]]])
packed = pack_padded_sequence(signals, lengths, batch_first=True, enforce_sorted=False)
layer = nn.RNN(1, 1, nonlinearity="relu", bias=False, batch_first=True)
with torch.no_grad():
    layer.weight_ih_l0.fill_(1.)
    layer.weight_hh_l0.fill_(1.)
    _, hidden = layer(packed)

# 末态的批轴已经按原输入次序排列。
values = hidden[0, :, 0]
reorder_again = False
if reorder_again:
    values = values[packed.unsorted_indices]
print("打包内部次序", packed.sorted_indices.tolist())
print("恢复输入次序", packed.unsorted_indices.tolist())
print("各样本末态", list(zip(identifiers, values.tolist())))
