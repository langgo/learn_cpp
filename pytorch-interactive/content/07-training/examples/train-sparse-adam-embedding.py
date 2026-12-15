import torch
from torch import nn

sparse = True
table = nn.Embedding(2, 1, sparse=sparse)
with torch.no_grad():
    table.weight.zero_()

optimizer = (torch.optim.SparseAdam if sparse else torch.optim.Adam)(
    table.parameters(), lr=0.1
)
for current in (0, 1):
    optimizer.zero_grad()
    table(torch.tensor([current])).sum().backward()
    grad = table.weight.grad
    if grad.is_sparse:
        print("梯度行索引", grad.coalesce().indices()[0].tolist())
    else:
        print("稠密梯度", grad.flatten().tolist())
    optimizer.step()
    print("更新后权重", [round(v, 6) for v in table.weight.flatten().tolist()])
