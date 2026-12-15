import torch

batches = [torch.tensor([1., 3., 7., 10.]), torch.tensor([11., 17., 20., 30.])]
edges = torch.tensor([0., 10., 20.])
use_shared_edges = True
reports = []
for readings in batches:
    valid = torch.isfinite(readings) & (readings >= 0) & (readings <= 20)
    counts, actual = torch.histogram(readings[valid], bins=edges if use_shared_edges else 2)
    reports.append(counts)
    print("边界", actual.tolist())
    print("桶", counts.int().tolist(), "另计", int((~valid).sum()))
print("列合计", torch.stack(reports).sum(0).int().tolist())
