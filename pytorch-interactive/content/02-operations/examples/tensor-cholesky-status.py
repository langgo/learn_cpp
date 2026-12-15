import torch

matrices = torch.tensor([[[4., 0.], [0., 2.]],
                         [[1., 2.], [2., 1.]],
                         [[2., 0.], [0., 4.]]], dtype=torch.float64)
rhs = torch.full((3, 2, 1), 4., dtype=matrices.dtype)
factor, info = torch.linalg.cholesky_ex(matrices, check_errors=False)
valid = info == 0
answers = torch.full_like(rhs, float("nan"))
answers[valid] = torch.cholesky_solve(rhs[valid], factor[valid])
print("状态", info.tolist())
print("通过位置", valid.tolist())
print("解", [[round(value, 6) for value in row] for row in answers.squeeze(-1).tolist()])
