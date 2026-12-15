import torch
from torch import nn

pre = True
layer = nn.TransformerEncoderLayer(2, 1, dim_feedforward=4,
                                   batch_first=True, dropout=0., norm_first=pre)
with torch.no_grad():
    for name, param in layer.named_parameters():
        if not name.startswith("norm"):
            param.zero_()
x = torch.tensor([[[1., 3.], [2., 6.]]])
result = layer(x)
print("形状", tuple(result.shape))
print("实际值", [[round(v, 4) for v in pair] for pair in result[0].tolist()])
