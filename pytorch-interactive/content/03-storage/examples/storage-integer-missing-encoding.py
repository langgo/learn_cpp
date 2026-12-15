import torch

raw = torch.tensor([[-999, 0, -3], [6, -999, 8]], dtype=torch.int32)
missing = raw == -999
convert = True
work = raw.to(torch.float32) if convert else raw
values = work.masked_fill(missing, torch.nan)
print("模型输入", values.device, values.dtype, values.tolist())
print("原采集", raw.dtype, raw.tolist())
