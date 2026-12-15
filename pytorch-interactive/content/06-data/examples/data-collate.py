import torch
from torch.nn.utils.rnn import pad_sequence
from torch.utils.data import DataLoader


def make_batch(samples):
    lengths = torch.tensor([len(sample) for sample in samples])
    values = pad_sequence(samples, batch_first=True, padding_value=0)
    return values, lengths


dataset = [torch.tensor([18, 20]), torch.tensor([20, 23, 24])]
loader = DataLoader(dataset, batch_size=2, collate_fn=make_batch)
for values, lengths in loader:
    print("values:", values.tolist())
    print("lengths:", lengths.tolist())
