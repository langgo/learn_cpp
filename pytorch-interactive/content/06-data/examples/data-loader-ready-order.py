import multiprocessing as mp

from torch.utils.data import DataLoader, Dataset


class Readings(Dataset):
    def __init__(self, release_first, later_read):
        self.release_first = release_first
        self.later_read = later_read

    def __len__(self):
        return 2

    def __getitem__(self, index):
        if index == 0:
            self.release_first.wait()
        else:
            self.later_read.set()
        return index


def keep_index(rows):
    return rows[0]


def main():
    context = mp.get_context("fork")
    release_first = context.Event()
    later_read = context.Event()
    in_order = True
    loader = DataLoader(
        Readings(release_first, later_read), batch_size=1, shuffle=False,
        num_workers=2, multiprocessing_context=context, in_order=in_order,
        collate_fn=keep_index,
    )
    batches = iter(loader)
    try:
        # 确保索引 1 的 worker 已运行，再按本次模式放行索引 0。
        assert later_read.wait(timeout=12)
        if in_order:
            release_first.set()
        first = next(batches)
        release_first.set()
        print("交付索引", [first] + list(batches))
    finally:
        release_first.set()


if __name__ == "__main__":
    main()
