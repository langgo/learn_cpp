import torch
from torch import nn

initial = torch.tensor([[1., 2.], [3., 4.]])
base = nn.Embedding.from_pretrained(initial)
separate = True
trained = nn.Embedding.from_pretrained(initial.clone() if separate else initial,
                                     freeze=False)
print("基准负责求导", base.weight.requires_grad)
print("参数身份相同", base.weight is trained.weight)
print("权重地址相同", base.weight.data_ptr() == trained.weight.data_ptr())
word = torch.tensor([1])
print("更新前基准", base(word).tolist())
optimizer = torch.optim.SGD(trained.parameters(), lr=.5)
optimizer.zero_grad()
trained(word).sum().backward()
optimizer.step()
print("更新后基准", base(word).tolist(), "试验", trained(word).tolist())
