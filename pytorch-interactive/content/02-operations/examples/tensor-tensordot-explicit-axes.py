import torch

readings = torch.tensor([[[1, 2], [3, 4]], [[5, 6], [7, 8]]])
factors = torch.tensor([[[1, 3], [2, 4]], [[5, 7], [6, 8]]])
axes = ([1, 2], [2, 0])
score = torch.tensordot(readings, factors, dims=axes)
reference = torch.einsum("spf,fkp->sk", readings, factors)
print("站点和方案", tuple(score.shape), score.tolist())
print("逐轴核对", torch.equal(score, reference))
