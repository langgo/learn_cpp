import torch

weight = torch.tensor(2., dtype=torch.float64, requires_grad=True)
predicted = 2 * weight
reference = 3 * weight
ledger = reference.to(torch.int64)
train_with_reference = True
target = reference if train_with_reference else ledger.to(torch.float64)

loss = (predicted - target).square()
loss.backward()
print("参考值与损失", target.item(), loss.item())
print("参考值连接求导", target.requires_grad)
print("权重梯度", weight.grad.item())
print("对账整数", ledger.item())
