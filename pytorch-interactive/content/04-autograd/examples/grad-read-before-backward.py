import torch

weight = torch.tensor(2.0, requires_grad=True)
weight.grad = torch.tensor(10.0)
loss = weight.square()
diagnostic, = torch.autograd.grad(loss, weight, retain_graph=True)
print("本次贡献", diagnostic.item())
print("保存的累积值", weight.grad.item())
loss.backward()
print("反传后累积", weight.grad.item())
