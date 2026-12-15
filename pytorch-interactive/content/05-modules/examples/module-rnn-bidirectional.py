import torch
from torch import nn

sequence = torch.tensor([[[1.], [2.], [4.]]])
rnn = nn.RNN(1, 1, batch_first=True, nonlinearity="relu",
             bias=False, bidirectional=True)
with torch.no_grad():
    # 固定两个方向的输入权重和循环权重，便于手算。
    for weight in rnn.parameters():
        weight.fill_(1)
    output, h_n = rnn(sequence)

print("逐时刻输出", output[0].tolist())
print("最后一个时刻", output[0, -1].tolist())
print("逐方向终态", h_n[:, 0, 0].tolist())
