import torch


def score(gain):
    return (gain * torch.tensor([2., 3.])).sum() + 7


gain = torch.tensor([4., 5.], requires_grad=True)
value = score(gain)
slope, = torch.autograd.grad(value, gain)
strict = False
print("得分和一阶梯度", value.item(), slope.tolist())
try:
    curvature = torch.autograd.functional.hessian(score, gain, strict=strict)
except RuntimeError as error:
    if "independent" not in str(error):
        raise
    print("严格检查发现一阶梯度与输入没有依赖")
else:
    print("二阶矩阵", curvature.tolist())
