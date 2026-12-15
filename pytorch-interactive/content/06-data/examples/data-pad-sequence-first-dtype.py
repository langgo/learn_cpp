import torch
from torch.nn.utils.rnn import pad_sequence
from torch.utils.data import DataLoader

integer = torch.tensor([4, 0])
floating = torch.tensor([1.5, -.75, -2.25])
normalize = True


def collate(samples):
    # 统一输出的 dtype，再按同一规则补齐波形。
    ready = [wave.to(torch.float32) for wave in samples] if normalize else samples
    return pad_sequence(ready, batch_first=True)


for rows in ([integer, floating], [floating, integer]):
    batch = next(iter(DataLoader(rows, batch_size=2, collate_fn=collate)))
    print(batch.dtype, batch.tolist())
