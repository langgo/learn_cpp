import torch

positions = torch.tensor([[4, 0, 4, 0, 2], [6, 3, 1, 3, 5]])
values = torch.tensor([5., 2., 7., 4., 1.], dtype=torch.float32)
coo = torch.sparse_coo_tensor(positions, values, (6, 8), check_invariants=True).coalesce()
csr = coo.to_sparse_csr()
ptr, columns, values = csr.crow_indices(), csr.col_indices(), csr.values()
print("行指针", ptr.tolist())

row = 4
start, stop = ptr[row].item(), ptr[row + 1].item()
print("这一行", list(zip(columns[start:stop].tolist(), values[start:stop].tolist())))

def payload(*arrays):
    return sum(a.numel() * a.element_size() for a in arrays)

print("有效载荷", payload(coo.indices(), coo.values()), payload(ptr, columns, values))
