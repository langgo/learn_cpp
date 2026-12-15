from io import BytesIO

import torch

value = torch.tensor([1.0, -2.0], dtype=torch.float32)
bits = value.view(torch.int32)
save_both = False
record = (value, bits) if save_both else value
checkpoint = BytesIO()
torch.save(record, checkpoint)
checkpoint.seek(0)

loaded = torch.load(checkpoint, weights_only=True)
restored_bits = loaded.view(torch.int32)
print("数值", loaded.tolist())
print("位模式", [f"{n & 0xffffffff:08x}" for n in restored_bits.tolist()])
print("共享首地址", loaded.data_ptr() == restored_bits.data_ptr())
