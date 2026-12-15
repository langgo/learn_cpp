import torch
from torch import nn

template = nn.TransformerEncoderLayer(d_model=2, nhead=1, dim_feedforward=4,
                                      batch_first=True, dropout=0)
change = True
with torch.no_grad():
    template.linear1.weight.fill_(2.)
    encoder = nn.TransformerEncoder(template, num_layers=2, enable_nested_tensor=False)
    first = encoder.layers[0].linear1.weight
    second = encoder.layers[1].linear1.weight
    print("初值相等", first.equal(second), "同一个参数", first is second)
    if change:
        first[0, 0] = 9.

print("第一层、第二层、模板", first[0, 0].item(), second[0, 0].item(),
      template.linear1.weight[0, 0].item())
