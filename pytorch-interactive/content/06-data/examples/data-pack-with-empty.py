import torch
from torch.nn.utils.rnn import pack_sequence, pad_packed_sequence

inputs = [torch.tensor(row, dtype=torch.int64) for row in [[4], [], [5, 6]]]
filter_empty = True
positions = [i for i, seq in enumerate(inputs) if seq.numel() or not filter_empty]
result = torch.full((len(inputs),), -1)

if positions:
    packed = pack_sequence([inputs[i] for i in positions], enforce_sorted=False)
    padded, lengths = pad_packed_sequence(packed, batch_first=True)
    result[positions] = padded[torch.arange(len(positions)), lengths - 1]

print("参与打包的原行", positions)
print("原顺序末值", result.tolist())
