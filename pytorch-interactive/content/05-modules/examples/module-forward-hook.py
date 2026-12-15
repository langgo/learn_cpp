import torch
from torch import nn

class Model(nn.Module):
    def __init__(self):
        super().__init__()
        self.shared = nn.Identity()

    def forward(self, x):
        first = self.shared(x + 1)
        first.add_(10)
        second = self.shared(2 * first)
        return second.add_(5)

model = Model()
captured = []

def save_output(module, inputs, output):
    captured.append(output.detach().clone())

handle = model.shared.register_forward_hook(save_output)
try:
    result = model(torch.tensor([1.0, -1.0]))
finally:
    handle.remove()

print("最终输出", result.tolist())
print("两次调用", [sample.tolist() for sample in captured])
model(torch.tensor([0.0, 0.0]))
print("移除后记录数", len(captured))
