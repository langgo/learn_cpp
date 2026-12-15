import torch

def publish(dst, src):
    dst.copy_(src)

buffer = torch.full((2, 3), -1, dtype=torch.int64)
reader = buffer.view(-1)
for values in ([[2.0, 4.0, 6.0]], [[1.0], [5.0]]):
    publish(buffer, torch.tensor(values))
    print(reader.tolist(), reader.dtype)
