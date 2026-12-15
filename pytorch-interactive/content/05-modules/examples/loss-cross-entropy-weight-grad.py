import torch
from torch import nn

logits = torch.zeros(1, 2, requires_grad=True)
weights = torch.tensor([2., 3.], requires_grad=True)
use_probability = True
target = torch.tensor([[1., 0.]]) if use_probability else torch.tensor([0])
loss_fn = nn.CrossEntropyLoss(weight=weights, reduction="sum")

try:
    loss = loss_fn(logits, target)
except RuntimeError as error:
    if "nll_loss_forward" not in str(error) or "weight" not in str(error):
        raise
    print("前向拒绝可导的类别权重")
else:
    loss.backward()
    print("损失", round(loss.item(), 4))
    print("分数梯度", logits.grad.tolist())
    print("类别权重梯度", [round(x, 4) for x in weights.grad.tolist()])
