import torch
from torch import nn

table = torch.tensor([[-4., -1.], [-2., -5.], [100., 100.]])
ignore_padding = True
model = nn.EmbeddingBag.from_pretrained(table, mode="max", include_last_offset=True,
                                        padding_idx=2 if ignore_padding else None)
ids = torch.tensor([0, 1, 2, 2])
starts = torch.tensor([0, 3, 4, 4])
print("逐袋读数", model(ids, starts).tolist())
