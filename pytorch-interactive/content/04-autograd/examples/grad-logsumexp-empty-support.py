import torch

scores = torch.tensor([[0., 0., 1.], [1., 2., 3.]], requires_grad=True)
inf = float("inf")
bias = torch.tensor([[0., 0., -inf], [-inf, -inf, -inf]])
allowed = (~bias.isneginf()).any(dim=1)
mask_early = True
adjusted = scores + bias
if mask_early:
    kept = torch.logsumexp(adjusted[allowed], dim=1)
else:
    kept = torch.logsumexp(adjusted, dim=1)[allowed]
loss = kept.sum()
loss.backward()
print("有效损失", round(loss.item(), 6))
print("两行梯度", scores.grad.tolist())
