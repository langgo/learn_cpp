import torch
from torch.utils.data import ChainDataset, ConcatDataset, DataLoader
from torch.utils.data import IterableDataset, TensorDataset


history = TensorDataset(torch.tensor([10, 20]))


class HistoricalRows(IterableDataset):
    def __iter__(self):
        for index in range(len(history)):
            yield history[index][0]


class LiveRows(IterableDataset):
    def __iter__(self):
        yield torch.tensor(30)
        yield torch.tensor(40)


use_chain = True
if use_chain:
    combined = ChainDataset([HistoricalRows(), LiveRows()])
else:
    combined = ConcatDataset([history, LiveRows()])
print("批次", [batch.tolist() for batch in DataLoader(combined, batch_size=3)])
