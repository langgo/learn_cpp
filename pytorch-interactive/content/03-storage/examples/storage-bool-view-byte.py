import torch

packet = torch.tensor([0, 255, 0], dtype=torch.uint8)
editor = packet != 0
editor[0] = True
print("编辑时", editor.tolist(), packet.tolist())
packet.copy_(editor.to(torch.uint8) * 255)
print("提交后", packet.tolist())

one_field = torch.zeros(1, dtype=torch.uint8)
use_protocol = True
if use_protocol:
    one_field.copy_(torch.tensor([True]).to(torch.uint8) * 255)
else:
    one_field.view(torch.bool)[0] = True
print("写入一个 True 后的字节", one_field.tolist())
