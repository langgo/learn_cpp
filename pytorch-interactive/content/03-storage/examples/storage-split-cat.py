import torch

source = torch.arange(6).reshape(2, 3)
parts = source.split(1, dim=0)
joined = torch.cat(parts, dim=0)
print("拼接后", source.tolist(), joined.tolist())

parts[0][0, 0] = 9
print("写分片后", source.tolist(), joined.tolist())

joined[1, 2] = 8
print("写拼接结果后", source.tolist(), joined.tolist())
