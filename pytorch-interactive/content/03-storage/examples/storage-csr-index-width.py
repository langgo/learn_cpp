import torch

index_dtype = torch.int32
row_offsets = torch.tensor([0, 1, 2, 3, 4], dtype=index_dtype)
columns = torch.tensor([2, 0, 1, 2], dtype=index_dtype)
values = torch.tensor([1., 2., 3., 4.], dtype=torch.float32)
matrix = torch.sparse_csr_tensor(row_offsets, columns, values, size=(4, 3),
                                 check_invariants=True)
pieces = (matrix.crow_indices(), matrix.col_indices(), matrix.values())
sizes = [piece.numel() * piece.element_size() for piece in pieces]
vector = torch.tensor([[10.], [20.], [30.]])
print("三个缓冲的类型", [piece.dtype for piece in pieces])
print("缓冲字节数", sizes, "合计", sum(sizes))
print("乘列向量", (matrix @ vector).flatten().tolist())
