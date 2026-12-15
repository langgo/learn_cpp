import torch

weight = torch.tensor(1., dtype=torch.float32, requires_grad=True)
exposure = torch.tensor([1.e-8, 1.], dtype=torch.float32)
rate = weight * exposure
# 差值很小时，避免先把 exp(-rate) 舍入成 1。
stable = True
probability = -torch.expm1(-rate) if stable else 1 - torch.exp(-rate)
loss = -probability.log().sum()
loss.backward()
print("概率", [f"{p:.6g}" for p in probability.tolist()])
print("损失", f"{loss.item():.6g}")
print("梯度", f"{weight.grad.item():.6g}")
