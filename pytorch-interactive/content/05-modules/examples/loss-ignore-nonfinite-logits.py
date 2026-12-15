import torch
from torch import nn

logits = torch.tensor([[0., 0.], [float("nan"), 0.]], requires_grad=True)
labels = torch.tensor([1, -100])
criterion = nn.CrossEntropyLoss(ignore_index=-100, reduction="none")
filter_rows = True
if filter_rows:
    valid = labels != -100
    selected_loss = criterion(logits[valid], labels[valid])
    loss = torch.zeros_like(labels, dtype=logits.dtype).masked_scatter(valid, selected_loss)
else:
    loss = criterion(logits, labels)

loss.sum().backward()
print("逐样本损失", [round(value, 6) for value in loss.tolist()])
print("每行梯度", logits.grad.tolist())
