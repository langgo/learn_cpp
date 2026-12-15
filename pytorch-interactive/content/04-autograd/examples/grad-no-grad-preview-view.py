import torch

readings = torch.tensor([4., 3., 5., 9.], requires_grad=True)
gain = torch.tensor(2., requires_grad=True)
preview_first = False
if preview_first:
    # 模拟误把预览时取得的视图用于训练。
    with torch.no_grad():
        segment = readings[1:3]
else:
    segment = readings[1:3]

loss = (segment * gain).sum()
loss.backward()
print("切片需要梯度", segment.requires_grad)
print("损失", loss.item())
print("原读数梯度", None if readings.grad is None else readings.grad.tolist())
print("增益梯度", gain.grad.item())
