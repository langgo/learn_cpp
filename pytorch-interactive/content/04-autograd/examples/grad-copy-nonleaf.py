from copy import deepcopy

import torch

gain = torch.tensor(3., requires_grad=True)
activation = 2 * gain
use_clone = True
copied = activation.clone() if use_clone else deepcopy(activation)
loss = copied.square()
loss.backward()
print("副本", copied.item(), "独立存储", copied.data_ptr() != activation.data_ptr())
print("增益梯度", gain.grad.item())
