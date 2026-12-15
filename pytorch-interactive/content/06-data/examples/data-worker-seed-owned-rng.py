import random

import torch
from torch.utils.data import DataLoader, Dataset, get_worker_info

class Readings(Dataset):
    def __init__(self):
        self.rng = random.Random(7)

    def __len__(self):
        return 4

    def __getitem__(self, index):
        worker = get_worker_info()
        return index, worker.id, self.rng.randrange(1_000_000)


def seed_reader(_):
    worker = get_worker_info()
    worker.dataset.rng.seed(worker.seed)


def collect(seed):
    setup = seed_reader
    batches = DataLoader(Readings(), batch_size=None, num_workers=2,
                         multiprocessing_context="spawn", worker_init_fn=setup,
                         generator=torch.Generator().manual_seed(seed))
    return list(batches)


if __name__ == "__main__":
    first = collect(2026)
    print("索引、worker 和增强值", first)
    print("同种子重跑相同", first == collect(2026))
    print("换种子后改变", first != collect(2027))
