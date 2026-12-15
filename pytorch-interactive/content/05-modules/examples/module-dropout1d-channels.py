import torch
from torch import nn

input_values = torch.ones((2, 3, 8))
layer = nn.Dropout1d(p=0.5)
layer.train()
same_channel = []
allowed_values = []
for _ in range(5):
    output = layer(input_values)
    same_channel.append(bool((output == output[..., :1]).all()))
    allowed_values.append(bool(((output == 0) | (output == 2)).all()))

print("每路整段同值", all(same_channel))
print("训练值为零或两倍", all(allowed_values))
print("评估原样返回", torch.equal(layer.eval()(input_values), input_values))
