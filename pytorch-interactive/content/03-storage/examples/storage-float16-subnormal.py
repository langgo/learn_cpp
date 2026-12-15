import torch

raw = torch.tensor([0., 2.**-26, 2.**-24, 2.**-14, -2.**-26, -2.**-24])
archived = raw.half()
use_cutoff = False
gone = raw.abs() < torch.finfo(torch.float16).tiny if use_cutoff else archived == 0
state = torch.where(raw == 0, 0, torch.where(gone, 1, 2))
print("tiny", torch.finfo(torch.float16).tiny)
print("实际归档", archived.tolist())
print("状态", state.tolist())
