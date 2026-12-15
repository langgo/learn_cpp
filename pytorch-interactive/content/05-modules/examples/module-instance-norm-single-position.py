import torch
from torch import nn

remember = True
norm = nn.InstanceNorm1d(1, affine=False, momentum=1.0, track_running_stats=remember)
norm(torch.tensor([[[1., 3.]]]))
norm.eval()
for data in (torch.tensor([[[4.]]]), torch.tensor([[[9., 11.]]])):
    try:
        print("评估:", [round(x, 4) for x in norm(data).flatten().tolist()])
    except ValueError as error:
        print("评估诊断", type(error).__name__, "spatial element" in str(error))
print("运行统计", norm.running_mean, norm.running_var)
