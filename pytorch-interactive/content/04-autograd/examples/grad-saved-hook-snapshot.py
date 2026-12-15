import torch

readings = torch.tensor([3., 4.])
gain = torch.tensor(2., requires_grad=True)
keep_snapshot = True


def pack(value):
    # detach 保留原存储。clone 复制本次前向读取的数据。
    return value.detach().clone() if keep_snapshot else value.detach()


with torch.autograd.graph.saved_tensors_hooks(pack, lambda saved: saved):
    loss = (gain * readings).sum()
readings.add_(10.)
loss.backward()
print("前向损失和当前读数", loss.item(), readings.tolist())
print("增益梯度", gain.grad.item())
