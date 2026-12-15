import torch

a = torch.tensor([[1., 2.], [2., 4.]], requires_grad=True)
direct = True
if direct:
    area = a[0, 0] * a[1, 1] - a[0, 1] * a[1, 0]
else:
    area = torch.linalg.det(a)
gradient, = torch.autograd.grad(area, a)

print("面积为零", area.item() == 0.)
print("四项梯度", (gradient + 0.).tolist())
