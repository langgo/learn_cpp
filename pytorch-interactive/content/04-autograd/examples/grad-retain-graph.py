import torch

x = torch.tensor(3., requires_grad=True)
loss = x * x
loss.backward(retain_graph=True)
print(x.grad.item())
loss.backward()
print("第二次", x.grad.item())
