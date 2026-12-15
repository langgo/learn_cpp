import torch

words = torch.tensor([[31, -128], [-1, 112]], dtype=torch.int8)
# 协议按无符号字段解释，但原始字节存放在有符号类型里。
shifted = words >> 4
mask_high = True
high = (shifted & 15) if mask_high else shifted
low = words & 15
print("直接右移", shifted.tolist())
print("高四位", high.tolist())
print("低四位", low.tolist())
