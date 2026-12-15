import torch
from torch.nn import functional as F

a = torch.tensor(.25, dtype=torch.float64, requires_grad=True)
student = torch.stack((a, 1 - a))
teacher = torch.tensor([.5, .5], dtype=torch.float64)
student_first = True
p, q = (student, teacher) if student_first else (teacher, student)
builtin = F.kl_div(q.log(), p, reduction="sum")
explicit = (p * (p.log() - q.log())).sum()
recorded, = torch.autograd.grad(builtin, a)
reference, = torch.autograd.grad(explicit, a)
torch.testing.assert_close(recorded, reference)
print("损失", round(builtin.item(), 6))
print("学生比例梯度", round(recorded.item(), 6))
