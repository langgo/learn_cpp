import torch

raw = bytearray([10, 201, 30, 202])
use_strided_buffer = False
try:
    if use_strided_buffer:
        values = torch.frombuffer(memoryview(raw)[::2], dtype=torch.uint8)
    else:
        values = torch.frombuffer(raw, dtype=torch.uint8)[::2]
except RuntimeError as error:
    if not use_strided_buffer or "buffer" not in str(error):
        raise
    print("非连续缓冲被拒绝", type(error).__name__)
else:
    print("读数和步长", values.tolist(), values.stride())
    values[0] = 11
    print("张量写回", list(raw))
    raw[2] = 33
    print("原缓冲写回", values.tolist())
