import torch
from torch.distributions import Normal

torch.manual_seed(11)
mean = torch.tensor(2., requires_grad=True)
scale = torch.tensor(3., requires_grad=True)
normal = Normal(mean, scale)
sample = normal.rsample()
error = (sample - 1).square()
print("样本", round(sample.item(), 5), "可导", sample.requires_grad)
if sample.requires_grad:
    error.backward()
    print("均值与尺度梯度", [round(p.grad.item(), 5) for p in (mean, scale)])
else:
    print("抽样没有到分布参数的求导路径")
