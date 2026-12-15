import torch

packet = torch.tensor([99, 1, 1, 2, 2], dtype=torch.uint8)
body = packet[1:]
print("是否连续与偏移", body.is_contiguous(), body.storage_offset())
print("contiguous 后偏移", body.contiguous().storage_offset())

try:
    body.view(torch.int16)
except RuntimeError as error:
    if "storage_offset" not in str(error):
        raise
    print("按 int16 直接查看失败")

aligned = body.clone()
words = aligned.view(torch.int16)
print("复制后偏移与字值", aligned.storage_offset(), words.tolist())
print("原字节", packet.tolist())
