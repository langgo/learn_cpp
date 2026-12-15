import torch

raw = torch.tensor([[10, 11], [20, 21]])
chunks = raw.chunk(4, dim=0)
slots = raw.tensor_split(4, dim=0)
print("chunk 的各槽长度", [len(part) for part in chunks])
print("tensor_split 的各槽长度", [len(part) for part in slots])

edit = slots[0].clone()
edit[0, 0] = 99
print("改独立的槽", raw.tolist())
slots[0][0, 1] = 77
print("改原视图的槽", raw.tolist())
