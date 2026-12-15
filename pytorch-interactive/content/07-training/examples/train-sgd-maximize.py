import torch

weight = torch.tensor(1., requires_grad=True)
optimizer = torch.optim.SGD([weight], lr=0.25, maximize=True)
reward = -(weight - 3).square()
goal = reward
goal.backward()
print("奖励", reward.item())
print("梯度", weight.grad.item())
optimizer.step()
print("步后权重", weight.item())
