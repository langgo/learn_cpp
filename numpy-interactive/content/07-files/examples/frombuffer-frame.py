import numpy as np

frame = bytearray([0xAA, 0x01, 0x02, 0x03, 0x04, 0x55])
live = np.frombuffer(frame, dtype=">u2", count=2, offset=1)
saved = live.astype(np.uint16, copy=True)
live[1] = 0x0A0B
frame[2] = 0x05
print(live.tolist(), saved.tolist())
print(frame.hex(" "))
