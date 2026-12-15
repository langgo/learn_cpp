from struct import pack, unpack

import torch

packet = bytearray(bytes([31, 42]) + pack("=hh", 100, -2) + bytes([99]))
count = 2
try:
    readings = torch.frombuffer(packet, dtype=torch.int16, offset=2, count=count)
except ValueError as error:
    if count != -1:
        raise
    print("余下字节", len(packet) - 2, type(error).__name__)
else:
    readings[1] = 7
    print("读数", list(unpack("=hh", packet[2:6])))
    print("两端", list(packet[:2]), packet[-1])
