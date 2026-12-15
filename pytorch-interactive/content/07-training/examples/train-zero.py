import torch
from torch import nn

weight = nn.Parameter(torch.tensor(1.0))
optimizer = torch.optim.SGD([weight], lr=0.25, momentum=0.5)

weight.square().backward()
optimizer.step()
print(f"first step {weight.item():.2f}")

optimizer.zero_grad(set_to_none=True)
print("cleared grad", weight.grad)
# 刻意不做第二次反向传播，观察优化器如何处理当前梯度。
optimizer.step()
print(f"second step {weight.item():.2f}")
