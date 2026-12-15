import torch
from torch import nn

options = dict(kernel_size=3, stride=2, padding=1, bias=False)
encoder = nn.Conv1d(1, 1, **options)
decoder = nn.ConvTranspose1d(1, 1, **options)
with torch.no_grad():
    for layer in (encoder, decoder):
        layer.weight.copy_(torch.tensor([[[0.0, 1.0, 0.0]]]))

rows = [[1, 9, 2, 8, 3], [1, 7, 2, 6, 3, 5], [1, 70, 2, 60, 3, 50]]
with torch.inference_mode():
    for values in rows:
        source = torch.tensor(values, dtype=torch.float32).reshape(1, 1, -1)
        code = encoder(source)
        default = decoder(code)
        requested = decoder(code, output_size=source.shape)
        print("原长度", source.shape[-1], "编码", code.flatten().tolist())
        print("默认与指定长度", default.shape[-1], requested.shape[-1])
        print("恢复值", requested.flatten().tolist())
