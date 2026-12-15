import warnings

import torch
from torch import nn

apply_to_output = True
with warnings.catch_warnings(record=True) as notices:
    warnings.simplefilter("always")
    rnn = nn.RNN(1, 1, batch_first=True, nonlinearity="relu",
                 bias=False, dropout=0. if apply_to_output else 1.)
print("内建 Dropout 配置警告", bool(notices))
with torch.no_grad():
    rnn.weight_ih_l0.fill_(1.)
    rnn.weight_hh_l0.fill_(1.)

drop = nn.Dropout(1.)
readings = torch.tensor([[[2.], [3.], [4.]]])
for train in (True, False):
    rnn.train(train)
    drop.train(train)
    output, state = rnn(readings)
    visible = drop(output) if apply_to_output else output
    print("训练" if train else "评估", visible.flatten().tolist(), "终态", state.item())
