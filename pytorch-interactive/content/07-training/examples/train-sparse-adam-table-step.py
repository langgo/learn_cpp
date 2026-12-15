import torch
from torch import nn

embedding = nn.Embedding(2, 1, sparse=True, dtype=torch.float64)
with torch.no_grad():
    embedding.weight.zero_()
optimizer = torch.optim.SparseAdam(embedding.parameters(), lr=1., betas=(.5, .5))
prime_table = True

# 第一次查到词 1 以前，另一个词已经让整表做过一步。
sequence = [0, 1] if prime_table else [1]
for index in sequence:
    optimizer.zero_grad()
    embedding(torch.tensor([index])).sum().backward()
    optimizer.step()
    info = optimizer.state[embedding.weight]
    print("词号和表步数", index, info["step"])
    print("当前词的权重和矩", round(embedding.weight[index].item(), 6),
          info["exp_avg"][index].item(), info["exp_avg_sq"][index].item())
