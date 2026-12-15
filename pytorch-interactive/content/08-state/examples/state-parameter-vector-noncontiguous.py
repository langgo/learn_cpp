import torch
from torch import nn
from torch.nn.utils import parameters_to_vector, vector_to_parameters

weight = nn.Parameter(torch.arange(6.).reshape(2, 3).T)
bias = nn.Parameter(torch.arange(6., 9.))
observer = weight.detach()[:, 1]
try:
    parameters_to_vector([weight, bias])
except RuntimeError:
    print("标准打包拒绝非连续参数", True)

# 按逻辑行读取。cat 生成独立的工作向量。
packed = torch.cat([weight.detach().reshape(-1), bias.detach()])
print("初值", packed.tolist())
packed.add_(10.)
write_back = True
with torch.no_grad():
    if write_back:
        weight.copy_(packed[:weight.numel()].reshape(weight.shape))
        bias.copy_(packed[weight.numel():])
    else:
        vector_to_parameters(packed, [weight, bias])
packed.add_(100.)
print("步长和权重", weight.stride(), weight.tolist())
print("偏置", bias.tolist())
print("已有监控", observer.tolist())
