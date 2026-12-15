import torch

packet = bytearray([0])
handle_empty = True
if not packet or len(packet) != 1 + packet[0]:
    raise ValueError("报文长度不符")
count = packet[0]
try:
    if handle_empty and count == 0:
        values = torch.empty(0, dtype=torch.uint8)
    else:
        values = torch.frombuffer(packet, dtype=torch.uint8, count=count, offset=1)
except ValueError as error:
    if handle_empty or not any(word in str(error) for word in ("buffer", "offset")):
        raise
    print("借用空负载被拒绝", type(error).__name__)
else:
    print("读数", tuple(values.shape), values.dtype, values.tolist())
