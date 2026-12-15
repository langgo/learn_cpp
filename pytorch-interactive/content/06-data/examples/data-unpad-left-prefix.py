import torch
from torch.nn.utils.rnn import pad_sequence, unpad_sequence

rows = [torch.tensor([0,8,9]), torch.tensor([0,4]),
        torch.empty((0,),dtype=torch.int64)]
lengths = torch.tensor([row.numel() for row in rows])
padded = pad_sequence(rows,batch_first=True,padding_side="left")
left_aware = True
if left_aware:
    width = padded.size(1)
    restored = [row[width-length:] for row,length in zip(padded,lengths.tolist())]
else:
    restored = unpad_sequence(padded,lengths,batch_first=True)
print("补齐", padded.tolist())
print("还原", [row.tolist() for row in restored])
