import torch
from torch import nn

initial = torch.tensor([[9.0, 8.0], [1.0, 2.0]])
frozen = nn.Embedding.from_pretrained(initial.clone(), padding_idx=0)
trainable = nn.Embedding.from_pretrained(initial.clone(), freeze=False, padding_idx=0)

ids = torch.tensor([0, 1])
print("读取的初值", trainable(ids).tolist())
print("损失开启求导", frozen(ids).square().sum().requires_grad,
      trainable(ids).square().sum().requires_grad)

optimizer = torch.optim.SGD(trainable.parameters(), lr=0.25)
trainable(ids).square().sum().backward()
print("梯度", trainable.weight.grad.tolist())
optimizer.step()
print("微调后的表", trainable.weight.tolist())
