import numpy as np
import torch

samples = np.array([2., 3.], dtype=np.float32)
captured = torch.from_numpy(samples)
weight = torch.tensor(1., requires_grad=True)
snapshot = True
# 保留前向和反传共用的输入快照。
training_input = captured.clone() if snapshot else captured
loss = (training_input * weight).sum()

editor = torch.from_numpy(samples)
editor[0] = 9.
loss.backward()
print("原前向", loss.item())
print("反传输入值", training_input.tolist())
print("权重梯度", weight.grad.item())
