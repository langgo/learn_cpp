import torch

table = torch.tensor([10, 20, 30, 40])
cuts = [1, 3]
parts = torch.tensor_split(table, cuts)
print("写入前三片", [part.tolist() for part in parts])
parts[0].add_(100)
print("写入后三片", [part.tolist() for part in parts])
print("原表", table.tolist())
