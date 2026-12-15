import torch
from torch import nn

table = nn.Embedding(3, 1, sparse=True, dtype=torch.float64)
with torch.no_grad():
    table.weight.zero_()

optimizer = torch.optim.Adagrad(
    table.parameters(), lr=1.0, lr_decay=1.0, initial_accumulator_value=1.0
)
for rows in ([0, 0], [1, 1]):
    optimizer.zero_grad(set_to_none=True)
    table(torch.tensor(rows)).sum().backward()
    gradient = table.weight.grad.coalesce()
    print("合并梯度", gradient.indices().tolist(), gradient.values().flatten().tolist())
    # 此处按小例验证稀疏张量构造的不变量。
    with torch.sparse.check_sparse_tensor_invariants():
        optimizer.step()
    state = optimizer.state[table.weight]
    print("步号和平方和", int(state["step"].item()), state["sum"].flatten().tolist())
print("词表", [round(value, 6) for value in table.weight.detach().flatten().tolist()])
