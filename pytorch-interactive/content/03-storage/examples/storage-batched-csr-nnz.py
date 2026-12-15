import torch

batch = torch.tensor([[[0., 2., 0.], [0., 0., 0.]],
                      [[3., 0., 0.], [0., 0., 4.]]])
use_csr = False
try:
    result = batch.to_sparse_csr() if use_csr else batch.to_sparse().coalesce()
except RuntimeError as error:
    if not use_csr or "specified elements" not in str(error):
        raise
    print("批量 CSR 被拒绝", type(error).__name__)
else:
    print("形状", tuple(result.shape))
    print("坐标", result.indices().T.tolist())
    print("值", result.values().tolist())
    print("复原", torch.equal(result.to_dense(), batch))
