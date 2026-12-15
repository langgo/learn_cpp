import torch

table = torch.tensor([[4, 7, 9]])
reader = table
panel = table.squeeze(0)
print("采集形状", tuple(reader.shape))
print("面板形状", tuple(panel.shape))
panel[1] = 8
print("采集端读取", reader.tolist())
