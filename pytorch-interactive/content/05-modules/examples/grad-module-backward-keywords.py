import torch
from torch import nn

class Scale(nn.Module):
    def forward(self, reading, *, gain):
        return reading * gain

layer = Scale()
def capture(module, inputs, outputs):
    print("模块记录", [value.tolist() if value is not None else None for value in inputs])

layer.register_full_backward_hook(capture)
reading = torch.tensor([2., 3.], requires_grad=True)
gain = torch.tensor([4., 5.], requires_grad=True)
inspect_gain = True
loss = (layer(reading, gain=gain) * torch.tensor([1., 2.])).sum()
loss.backward()
print("读数梯度", reading.grad.tolist())
if inspect_gain:
    print("关键字增益梯度", gain.grad.tolist())
