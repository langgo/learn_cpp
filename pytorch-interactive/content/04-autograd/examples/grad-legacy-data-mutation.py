import torch

x = torch.tensor(2., requires_grad=True)
loss = x.square()
snapshot = x.detach().clone()

snapshot.fill_(3.)
loss.backward()
print("原值", x.item())
print("前向结果", loss.item())
print("梯度", x.grad.item())
