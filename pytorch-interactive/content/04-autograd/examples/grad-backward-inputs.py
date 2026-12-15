import torch

gain = torch.tensor(3., requires_grad=True)
offset = torch.tensor(1., requires_grad=True)
# 模拟本轮之前已经写入的增益梯度。
gain.grad = torch.tensor(1.)
loss = (gain * 2 + offset - 4).square()
only_offset = True
loss.backward(inputs=[offset] if only_offset else None)
print("损失", loss.item())
print("增益和偏置梯度", gain.grad.item(), offset.grad.item())
