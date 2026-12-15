import torch
from torch.nn.utils.rnn import pack_padded_sequence

frames = torch.tensor([[10, 11, 0], [20, 21, 22]])
labels = frames * 10
lengths = torch.tensor([2, 3])
packed_frames = pack_padded_sequence(frames, lengths, batch_first=True, enforce_sorted=False)
packed_labels = pack_padded_sequence(labels, lengths, batch_first=True, enforce_sorted=False)
mask = torch.arange(3) < lengths[:, None]
aligned = packed_labels.data
print("逐时有效数", packed_frames.batch_sizes.tolist())
print("帧与标签", list(zip(packed_frames.data.tolist(), aligned.tolist())))
print("逐项匹配", torch.equal(packed_frames.data * 10, aligned))
