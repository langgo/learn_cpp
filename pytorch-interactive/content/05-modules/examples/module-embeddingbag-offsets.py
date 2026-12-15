import torch
from torch import nn

weights = torch.tensor([[9.0, 9.0], [2.0, 4.0], [8.0, 10.0]])
table = nn.EmbeddingBag.from_pretrained(
    weights, mode="mean", include_last_offset=True, padding_idx=0,
)
items = torch.tensor([1, 2, 1, 0, 0, 2])
offsets = torch.tensor([0, 4, 4, 5, 6])
print("每组原始长度", offsets.diff().tolist())
print("分组均值", table(items, offsets).tolist())
