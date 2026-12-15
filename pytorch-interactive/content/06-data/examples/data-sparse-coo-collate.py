import torch
from torch.utils.data import DataLoader

samples = [
    (torch.sparse_coo_tensor([[0, 2]], [1., 3.], (4,), check_invariants=True), 10),
    (torch.sparse_coo_tensor([[1]], [2.], (4,), check_invariants=True), 20),
]

def stack_sparse(rows):
    terms, labels = zip(*rows)
    batch = torch.stack(terms).coalesce()
    return batch, torch.tensor(labels, dtype=torch.int64)

custom = True
loader = DataLoader(samples, batch_size=2, collate_fn=stack_sparse if custom else None)
features, labels = next(iter(loader))
print("布局与形状", features.layout, tuple(features.shape))
print("坐标、值与标签", features.indices().tolist(), features.values().tolist(), labels.tolist())
