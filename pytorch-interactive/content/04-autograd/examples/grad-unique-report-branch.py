import torch

scores = torch.tensor([2., 2., 6.], requires_grad=True)
use_full_scores = True
if use_full_scores:
    loss = scores.square().sum()
    loss.backward()
    report = scores.detach().unique()
    print("损失及梯度", loss.item(), scores.grad.tolist())
    print("去重报表", report.tolist())
else:
    distinct = scores.unique()
    print("要求梯度", distinct.requires_grad)
    distinct.sum().backward()
