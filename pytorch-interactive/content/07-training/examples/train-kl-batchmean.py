import torch
from torch.nn import functional as F

z = torch.nn.Parameter(torch.zeros((1, 2), dtype=torch.float64))
target = torch.tensor([0])
teacher = z.new_tensor([[0.1, 0.9]])
step = torch.optim.SGD([z], lr=0.1)

# KL 先沿类别维求和，再以样本数作分母。
denominator = z.shape[0]
kl = F.kl_div(z.log_softmax(dim=1), teacher, reduction="sum") / denominator
combined = F.cross_entropy(z, target) + 2 * kl
combined.backward()
print("学生梯度", [round(x, 4) for x in z.grad[0].tolist()])
step.step()
print("更新后分数", [round(x, 4) for x in z[0].tolist()])
