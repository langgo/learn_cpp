import torch

systems = torch.tensor([[[2., 0.], [0., 3.]], [[1., 1.], [0., 2.]]])
observations = torch.tensor([[4., 6.], [9., 12.]])
keep_rhs_columns = True
# 让共享的两列观测有独立的批轴。
rhs = observations.unsqueeze(0) if keep_rhs_columns else observations
solution = torch.linalg.solve(systems, rhs)
print("解的形状和值", tuple(solution.shape), solution.tolist())
print("回代第一台", (systems[0] @ solution[0]).tolist())
