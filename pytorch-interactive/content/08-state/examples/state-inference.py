import torch
from torch import nn

model = nn.Sequential(nn.Linear(1, 1, bias=False), nn.Dropout(p=1.0))
nn.init.constant_(model[0].weight, 3.0)

model.eval()
with torch.inference_mode():
    prediction = model(torch.tensor([[2.0]]))

print("预测值:", prediction.item())
print("记录梯度:", prediction.requires_grad)
print("推理张量:", torch.is_inference(prediction))
