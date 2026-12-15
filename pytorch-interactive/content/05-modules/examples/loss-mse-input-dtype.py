import torch
from torch import nn
from torch.nn import functional as F

model = nn.Linear(1, 1, bias=False, dtype=torch.float32)
with torch.no_grad():
    model.weight.zero_()
source = torch.tensor([[3.]], dtype=torch.float32)
archive = torch.tensor([[2.]], dtype=torch.float64)
prediction = model(source)
target = archive.to(prediction.dtype)
loss = F.mse_loss(prediction, target)
loss.backward()
print("预测和目标", prediction.dtype, target.dtype)
print("损失", loss.dtype, loss.item())
print("权重梯度", model.weight.grad.dtype, model.weight.grad.item())
print("档案保留", archive.dtype)
