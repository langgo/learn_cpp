import torch

scores = torch.tensor([[10., 20., 30.], [40., 50., 60.]])
saved = torch.tensor([[2, 0], [1, 2]], dtype=torch.int16)
working = saved.int()
long_for_take = True
print("整表按同一表头", scores.index_select(1, working[0]).tolist())
print("按行 gather", scores.gather(1, working).tolist())
index_for_take = working.long() if long_for_take else working
print("按行 take", scores.take_along_dim(index_for_take, dim=1).tolist())
print("原归档类型与字节数", saved.dtype, saved.numel() * saved.element_size())
