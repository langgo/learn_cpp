import torch

prediction = torch.tensor(2.25, requires_grad=True)
reported = prediction.round()
loss = (prediction - 3).square()
loss.backward()
print("界面数值", reported.item())
print("损失", loss.item())
print("梯度", prediction.grad.item())
