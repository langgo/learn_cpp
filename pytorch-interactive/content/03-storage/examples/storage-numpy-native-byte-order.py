import numpy as np
import torch

packet = bytearray.fromhex("00 01 ff fe 01 00")
wire = np.frombuffer(packet, dtype=">i2")
print("报文值", wire.tolist())

use_native = True
source = wire.astype(np.int16) if use_native else wire
readings = torch.from_numpy(source)
readings[1] = 99
print("张量", readings.tolist(), readings.dtype)
print("中间数组", source.tolist())
print("原报文", packet.hex(" "))
