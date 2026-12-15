import torch

reference = torch.sparse_coo_tensor(
    [[0, 1], [0, 1]], [3., 4.], (2, 2), check_invariants=True
).coalesce()
candidate = torch.sparse_coo_tensor(
    [[1, 0, 0], [1, 0, 0]], [4., 1., 2.], (2, 2), check_invariants=True
)
canonicalize = True
if canonicalize:
    reference = reference.coalesce()
    candidate = candidate.coalesce()
try:
    torch.testing.assert_close(candidate, reference)
except AssertionError:
    print("稀疏验收", False)
else:
    print("稀疏验收", True)
