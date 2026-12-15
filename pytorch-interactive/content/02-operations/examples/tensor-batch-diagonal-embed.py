import torch

gain = torch.tensor([[2, -1], [3, 4]])
readings = torch.tensor([[1, 2], [3, 4]])
build_batch = True
matrices = torch.diag_embed(gain) if build_batch else torch.diag(gain)
print("系数", tuple(matrices.shape), matrices.tolist())
if build_batch:
    calibrated = (matrices @ readings[..., None]).squeeze(-1)
    print("校准", calibrated.tolist())
