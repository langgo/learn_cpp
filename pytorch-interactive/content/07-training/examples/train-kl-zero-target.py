import torch
from torch.nn import functional as F

student_log = torch.tensor([[0.25, 0.5, 0.25]]).log()
teacher = torch.tensor([[0., 0.5, 0.5]])
log_target = False
target = teacher.log() if log_target else teacher
terms = F.kl_div(student_log, target, reduction="none", log_target=log_target)

print("目标输入", target.tolist())
print("空类别项有限", terms[0, 0].isfinite().item())
print("总损失", round(terms.sum().item(), 6))
