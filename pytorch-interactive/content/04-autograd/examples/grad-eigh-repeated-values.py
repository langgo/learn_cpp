import torch

directions = torch.tensor([[1., 0.], [0., 1.], [0., 0.]],
                          dtype=torch.float64, requires_grad=True)
probe = torch.ones(3, dtype=directions.dtype)
eigenvalues, vectors = torch.linalg.eigh(directions @ directions.T)
print("特征值", eigenvalues.detach().tolist())
use_original_basis = True
if use_original_basis:
    # 在原始的两个独立方向中求投影系数。
    coeff = torch.linalg.solve(directions.T @ directions, directions.T @ probe)
    projected = directions @ coeff
else:
    plane = vectors[:, -2:]
    projected = plane @ (plane.T @ probe)
score = projected.square().sum()
gradient, = torch.autograd.grad(score, directions)
print("得分与梯度有限性", score.item(), gradient.isfinite().all().item())
if gradient.isfinite().all():
    print("最后一行梯度", gradient[-1].tolist())
