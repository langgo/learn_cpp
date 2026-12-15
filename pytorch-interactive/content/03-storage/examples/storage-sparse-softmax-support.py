import torch

a = torch.sparse_coo_tensor([[1]], [0.], (3,), dtype=torch.float64,
                            check_invariants=True)
b = torch.sparse_coo_tensor([[0, 1]], [0., 0.], (3,), dtype=torch.float64,
                            check_invariants=True)
use_b = False
for name, sparse in (("当前", b if use_b else a),):
    dense = sparse.to_dense()
    after_sparse = torch.sparse.softmax(sparse, dim=0).coalesce()
    after_dense = torch.softmax(dense, dim=0)
    print(name, dense.tolist(), after_sparse.indices()[0].tolist())
    print("sparse", [round(v, 6) for v in after_sparse.to_dense().tolist()])
    print("dense", [round(v, 6) for v in after_dense.tolist()])
