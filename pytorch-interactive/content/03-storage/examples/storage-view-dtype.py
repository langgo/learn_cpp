import torch

readings = torch.tensor([1.0, -2.0], dtype=torch.float32)
numeric = readings.to(torch.int32)
view = readings.view(torch.int32)
saved = view.clone()

def hex_words(values):
    return [f"{value & 0xffffffff:08x}" for value in values.tolist()]

print("数值转换", hex_words(numeric))
print("位模式", hex_words(view))
readings[0] = 7.0
print("改原值后视图", hex_words(view))
print("快照回读", saved.view(torch.float32).tolist())
