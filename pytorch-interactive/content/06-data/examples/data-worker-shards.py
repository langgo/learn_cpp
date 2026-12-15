from torch.utils.data import DataLoader, IterableDataset, get_worker_info


class ReadingStream(IterableDataset):
    def __iter__(self):
        worker = get_worker_info()
        if worker is None:
            return iter(range(6))

        return iter(range(worker.id, 6, worker.num_workers))


def main():
    loader = DataLoader(
        ReadingStream(),
        batch_size=None,
        num_workers=2,
        multiprocessing_context="fork",
    )
    indices = list(loader)
    print("read count:", len(indices))
    print("sorted indices:", sorted(indices))


if __name__ == "__main__":
    main()
