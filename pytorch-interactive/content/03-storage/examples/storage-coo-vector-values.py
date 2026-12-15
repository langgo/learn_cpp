import torch

sites = torch.tensor([[0, 2]])
reports = torch.tensor([[0, 0], [4, 7]])
include_zero_site = True
if not include_zero_site:
    sites = sites[:, 1:]
    reports = reports[1:]

table = torch.sparse_coo_tensor(sites, reports, (3, 2), check_invariants=True).coalesce()
print("稀疏轴、稠密轴", table.sparse_dim(), table.dense_dim())
print("上报位置", table.indices().tolist())
print("每个位置的读数", table.values().tolist())
print("稠密值", table.to_dense().tolist())
