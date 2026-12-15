import torch
from torch import nn

torch.manual_seed(17)
model = nn.Transformer(d_model=4, nhead=2, num_encoder_layers=1,
                       num_decoder_layers=1, dim_feedforward=8,
                       batch_first=True, dropout=0.)
source = torch.tensor([[[0., 1., 2., 3.], [1., 0., -1., 2.]]])
padding = torch.tensor([[[9., -7., 8., -6.]]])
longer = torch.cat((source, padding), dim=1)
target = torch.tensor([[[3., 0., 2., -1.]]])
mask = torch.tensor([[False, False, True]])
mask_memory = True
with torch.no_grad():
    reference = model(source, target)
    actual = model(longer, target, src_key_padding_mask=mask,
                   memory_key_padding_mask=mask if mask_memory else None)
print("输出形状", tuple(actual.shape))
print("同无填充的分数一致", torch.allclose(actual, reference))
