import warnings
import torch

rows = torch.tensor([0, 1, 3])
cols = torch.tensor([0, 1, 2])
values = torch.tensor([10., 20., 30.])
freeze_coordinates = True
with warnings.catch_warnings(record=True):
    matrix = torch.sparse_csr_tensor(rows.clone() if freeze_coordinates else rows,
                                     cols.clone() if freeze_coordinates else cols,
                                     values, size=(2, 3), check_invariants=True)
print("构造后", matrix.to_dense().tolist())
rows[1] = 2
cols[1] = 2
values[1] = 25.
print("更正后", matrix.to_dense().tolist())
