import torch

matrices = torch.tensor([[[2., 0.], [0., 1.]], [[1., 0.], [0., 0.]]], requires_grad=True)
rhs = torch.tensor([[4., 3.], [4., 3.]])
with torch.no_grad():
    _, info = torch.linalg.solve_ex(matrices, rhs)
good = info.eq(0)
filter_early = True
if filter_early:
    solved = torch.linalg.solve(matrices[good], rhs[good])
    scores = torch.zeros(2)
    scores[good] = solved.sum(dim=-1)
else:
    solved, _ = torch.linalg.solve_ex(matrices, rhs)
    scores = torch.where(good, solved.sum(dim=-1), 0.)
scores.sum().backward()
print("分解状态", info.tolist())
print("得分", scores.tolist())
print("坏批梯度", matrices.grad[1].tolist())
print("好批梯度", matrices.grad[0].tolist())
