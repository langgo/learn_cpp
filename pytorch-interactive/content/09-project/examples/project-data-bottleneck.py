from time import perf_counter

import torch
from torch import nn
from torch.utils.data import DataLoader, TensorDataset

features = torch.tensor([[1.0, 1.0], [1.0, -1.0], [-1.0, 1.0], [-1.0, -1.0]])
targets = 2 * features[:, :1] - features[:, 1:] + 1
loader = DataLoader(TensorDataset(features, targets), batch_size=2, num_workers=0)

use_cached_batches = False
batches = list(loader) if use_cached_batches else loader
iterator = iter(batches)
torch.manual_seed(7)
model = nn.Linear(2, 1)
loss_fn = nn.MSELoss()
optimizer = torch.optim.SGD(model.parameters(), lr=0.1)

elapsed = {"取批": 0.0, "训练步": 0.0}
for _ in range(len(batches)):
    start = perf_counter()
    xb, yb = next(iterator)
    elapsed["取批"] += perf_counter() - start

    start = perf_counter()
    optimizer.zero_grad()
    loss = loss_fn(model(xb), yb)
    loss.backward()
    optimizer.step()
    elapsed["训练步"] += perf_counter() - start

print("批次来源", "预先缓存" if use_cached_batches else "DataLoader")
print("批次数", len(batches))
print("计时阶段", ", ".join(elapsed))
# 本机检查耗时时，取消下一行注释查看实际秒数。
# print(elapsed)
