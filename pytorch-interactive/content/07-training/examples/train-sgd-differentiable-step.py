import torch

initial = torch.tensor(1., requires_grad=True)
weight = initial + 0.0
weight.retain_grad()
differentiable = True
optimizer = torch.optim.SGD([weight], lr=0.5, differentiable=differentiable)
training = 0.5 * (weight - 3).square()
weight.grad, = torch.autograd.grad(training, weight, create_graph=True)
optimizer.step()
validation = 0.5 * (weight - 4).square()
sensitivity, = torch.autograd.grad(validation, initial)
print("更新后的权重与验证损失", weight.item(), validation.item())
print("初始权重的验证梯度", sensitivity.item())
