import torch

coordinates = torch.tensor([[.5, .5], [1., .5], [2.5, 2.5], [3., 3.], [3.1, 1.]])
weights = torch.tensor([2., 1., 3., 4., 10.])
edges = (torch.tensor([0., 1., 3.]), torch.tensor([0., 2., 3.]))
only_outside = False
rows = slice(-1, None) if only_outside else slice(None)
counts = torch.histogramdd(coordinates[rows], bins=edges, weight=weights[rows]).hist
area = edges[0].diff()[:, None] * edges[1].diff()[None, :]
print("各格权重", counts.tolist())
if counts.sum() > 0:
    density = counts / counts.sum() / area
    library = torch.histogramdd(coordinates[rows], bins=edges, weight=weights[rows], density=True).hist
    print("概率密度", density.tolist())
    print("面积积分与库结果", (density * area).sum().item(), torch.allclose(density, library))
else:
    print("概率密度", None)
