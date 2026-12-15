import struct
import torch

header = b"HDR!"
packet = bytearray(header + struct.pack("=4h", 10, 100, 20, 200))
values = torch.frombuffer(packet, dtype=torch.int16, offset=len(header), count=4)
print(values.tolist())

channel = values[1::2]
channel[0] = -5
print(packet[:4] == header, struct.unpack_from("=4h", packet, 4))

# 字节 10 是最后一个 int16 的起点。
struct.pack_into("=h", packet, 10, 280)
print(channel.tolist())
