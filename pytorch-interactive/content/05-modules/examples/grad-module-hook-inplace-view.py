import torch
from torch import nn

layer = nn.Linear(2, 2, bias=False)
with torch.no_grad():
    layer.weight.copy_(torch.diag(torch.tensor([2., 3.])))


def capture(module, inputs, outputs):
    seen_input = None if inputs[0] is None else inputs[0].tolist()
    print("钩子梯度", seen_input, outputs[0].tolist())


layer.register_full_backward_hook(capture)
x = torch.tensor([[1., -2.], [-1., 2.]], requires_grad=True)

keep_inplace = False
# 改成返回新数据的激活，模块输出的钩子视图不被原地写入。
relu = nn.ReLU(inplace=keep_inplace)
result = relu(layer(x))
score = (result * torch.tensor([4., 5.])).sum()
score.backward()
print("分数和权重梯度", score.item(), layer.weight.grad.tolist())
