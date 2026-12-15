import torch

matrix = torch.tensor([[[1., 2.], [0., 1.]], [[1., 2.], [2., 4.]],
                       [[2., 0.], [1., 3.]]])
observed = torch.tensor([[8., 3.], [4., 8.], [4., 5.]])
strict = False
solved, info = torch.linalg.solve_ex(matrix, observed, check_errors=strict)
usable = info.eq(0)
published = solved.masked_fill(~usable[:, None], torch.nan)
replay = (matrix[usable] @ published[usable, :, None]).squeeze(-1)
print("可发布", usable.tolist())
print("解", published.tolist())
print("可用方程回代", torch.allclose(replay, observed[usable]))
