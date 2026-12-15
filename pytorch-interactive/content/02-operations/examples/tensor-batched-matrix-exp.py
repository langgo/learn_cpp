import torch

systems = torch.tensor([[[0., 2.], [0., 0.]], [[0., 0.], [-1., 0.]]])
state = torch.tensor([3., 4.])
reference = torch.eye(2) + systems
transitions = torch.linalg.matrix_exp(systems)
print("平方全零", torch.count_nonzero(systems @ systems).item() == 0)
print("转移矩阵", transitions.tolist())
print("下一步状态", (transitions @ state).tolist())
print("通过参考检查", torch.allclose(transitions, reference))
