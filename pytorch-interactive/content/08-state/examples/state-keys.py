import torch
from torch import nn

model = nn.Linear(2, 1, bias=False)
model.register_buffer("scale", torch.tensor(2.0))
model.register_buffer("scratch", torch.zeros(1), persistent=False)

print("参数:", list(dict(model.named_parameters())))
print("缓冲区:", list(dict(model.named_buffers())))
print("状态字典:", list(model.state_dict()))
