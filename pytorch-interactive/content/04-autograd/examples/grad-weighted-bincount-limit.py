import torch

values = torch.tensor([2., 3., 4.], requires_grad=True)
groups = torch.tensor([0, 1, 0])
use_index_add = True
if use_index_add:
    totals = values.new_zeros(2).index_add(0, groups, values)
else:
    totals = torch.bincount(groups, weights=values, minlength=2)
loss = (totals - torch.tensor([5., 4.])).square().sum()
print("组和与损失", totals.tolist(), loss.item())
try:
    loss.backward()
except RuntimeError as error:
    if "derivative" not in str(error):
        raise
    print("当前算子未提供权重的反向")
else:
    print("贡献梯度", values.grad.tolist())
