import torch
from torch import nn

logits = torch.tensor([[1., 9., .5, 0.], [8., 1., 0., .5]], requires_grad=True)
allowed = [torch.tensor([0, 2, 3]), torch.tensor([1, 3])]
targets = [2, 3]
compact_classes = True
loss_fn = nn.MultiMarginLoss(p=1, margin=1.)
values = []
for row, columns, target in zip(logits, allowed, targets):
    if compact_classes:
        # 对压紧后的类别表，标签也必须从全局号换成局部列号。
        scores = row[columns]
        label = (columns == target).nonzero()[0, 0]
    else:
        eligible = torch.zeros(row.shape, dtype=torch.bool)
        eligible[columns] = True
        scores = torch.where(eligible, row, -100.)
        label = torch.tensor(target)
    values.append(loss_fn(scores, label))

losses = torch.stack(values)
losses.mean().backward()
print("逐条损失", [round(value, 3) for value in losses.tolist()])
print("分数梯度", [[round(value, 3) for value in row] for row in logits.grad.tolist()])
