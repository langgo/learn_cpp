import warnings

import torch

packet = bytearray([1, 0, 1])
ids = torch.frombuffer(packet, dtype=torch.uint8)
table = torch.tensor([[10, 100], [20, 200], [30, 300]])
use_integers = True
chosen = ids.long() if use_integers else ids
with warnings.catch_warnings(record=True) as notices:
    warnings.simplefilter("always")
    result = table[chosen]

print("行、形状", result.tolist(), tuple(result.shape))
print("出现 uint8 掩码提示", any("uint8" in str(note.message) for note in notices))
print("原报文", list(packet))
