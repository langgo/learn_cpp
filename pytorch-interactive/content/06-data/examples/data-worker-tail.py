import torch
from torch.utils.data import DataLoader, IterableDataset, get_worker_info

class Rows(IterableDataset):
    def __iter__(self):
        worker = get_worker_info()
        if worker is None:
            return iter(range(13))
        return iter(range(worker.id, 13, worker.num_workers))

def python_batch(items):
    return items

if __name__ == "__main__":
    # 用 Python 列表传输 ID，便于验证批次边界，不依赖张量共享内存。
    separate = list(DataLoader(
        Rows(), num_workers=2, batch_size=4, drop_last=False,
        collate_fn=python_batch, multiprocessing_context="spawn", timeout=8,
    ))
    merged = list(DataLoader(
        Rows(), num_workers=2, batch_size=None,
        multiprocessing_context="spawn", timeout=8,
    ))
    batches = [merged[i:i+4] for i in range(0, len(merged), 4)]
    print(sorted(map(len, separate), reverse=True))
    print(list(map(len, batches)), sorted(merged) == list(range(13)))
