import torch

source = torch.tensor([2., 5.])
capsule = torch.utils.dlpack.to_dlpack(source)
live = torch.from_dlpack(capsule)
fresh = True
if fresh:
    another = torch.utils.dlpack.to_dlpack(source)
else:
    another = capsule
snapshot = torch.from_dlpack(another).clone()
source.add_(10)
print("源和在线视图", source.tolist(), live.tolist())
print("存档", snapshot.tolist())
