import torch

signal = torch.tensor([2., 4.], requires_grad=True)
report = torch.empty(2)
reuse_in_forward = False
if reuse_in_forward:
    result = torch.mul(signal, 3, out=report)
else:
    result = torch.mul(signal, 3)
result.sum().backward()
report.copy_(result.detach())
print("监控结果", report.tolist())
print("输入梯度", signal.grad.tolist())
