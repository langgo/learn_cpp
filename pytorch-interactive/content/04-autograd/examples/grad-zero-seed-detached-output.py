import torch

x = torch.tensor(2., requires_grad=True)
score = 3 * x
loss = (score - 5).square()
# 先让第二项留在图内，零种子使它不贡献梯度。
drop_graph = False
report_value = score.detach() if drop_graph else score
gradient, = torch.autograd.grad(
    (loss, report_value), x,
    grad_outputs=(torch.ones_like(loss), torch.zeros_like(report_value)),
)
print("返回梯度", gradient.item())
print("累积槽", x.grad)
