import torch

chosen = slice(0, 2)
for use_scores in (False, True):
    scores = torch.tensor([3.0, 1.0, 2.0], requires_grad=True)
    payload = torch.tensor([10.0, 20.0, 30.0], requires_grad=True)
    ordered = scores.sort()

    loss = payload[ordered.indices[chosen]].sum()
    if use_scores:
        loss = loss + ordered.values[chosen].sum()
    loss.backward()
    print("使用排序值", use_scores, "损失", loss.item())
    print("分数梯度", scores.grad)
    print("载荷梯度", payload.grad.tolist())
