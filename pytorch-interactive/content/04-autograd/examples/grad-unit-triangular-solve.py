import torch

coefficients = torch.tensor([[2., 9.], [3., 4.]], requires_grad=True)
rhs = torch.tensor([[2.], [8.]], requires_grad=True)
solution = torch.linalg.solve_triangular(
    coefficients, rhs, upper=False, unitriangular=True,
)
solution.square().sum().backward()
print("解", solution.flatten().tolist())
print("系数梯度", coefficients.grad.tolist())
print("右端梯度", rhs.grad.flatten().tolist())
