import torch

gain = torch.ones(2, requires_grad=True)
reading = torch.tensor([1., 2., 3., 4.])
by_source = True
if by_source:
    expanded = gain.repeat_interleave(2)
else:
    expanded = gain.repeat(2)
prediction = expanded * reading
loss = prediction.square().sum()
loss.backward()
print("预测", prediction.tolist(), "损失", loss.item())
print("各源梯度", gain.grad.tolist())
