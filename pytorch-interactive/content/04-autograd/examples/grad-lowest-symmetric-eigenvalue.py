import torch

a = torch.tensor(2., dtype=torch.float64, requires_grad=True)
b = torch.tensor(2., dtype=torch.float64, requires_grad=True)
coupling = a.new_tensor(1.)
matrix = torch.stack((a, coupling, coupling, b)).reshape(2, 2)
take_lowest = True
index = 0 if take_lowest else -1
value = torch.linalg.eigvalsh(matrix)[index]
loss = (value - 3).square()
da, db = torch.autograd.grad(loss, (a, b))
print("特征值和损失", round(value.item(), 6), round(loss.item(), 6))
print("两个梯度", round(da.item(), 6), round(db.item(), 6))
