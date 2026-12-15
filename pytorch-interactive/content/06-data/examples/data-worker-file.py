from pathlib import Path
from tempfile import TemporaryDirectory
from torch.utils.data import DataLoader, Dataset, get_worker_info

class Rows(Dataset):
    def __init__(self, path):
        self.path = path
        self.file = None

    def __len__(self):
        return 4

    def __getitem__(self, item):
        self.file.seek(item * 2)
        return get_worker_info().id, self.file.read(1).decode("ascii")

def initialize_worker(worker_id):
    dataset = get_worker_info().dataset
    dataset.file = open(dataset.path, "rb")

if __name__ == "__main__":
    with TemporaryDirectory() as directory:
        path = Path(directory) / "rows"
        path.write_bytes(b"A\nB\nC\nD\n")
        loader = DataLoader(
            Rows(path), batch_size=None, shuffle=False, num_workers=2,
            multiprocessing_context="spawn", worker_init_fn=initialize_worker,
        )
        rows = list(loader)
        print([row[1] for row in rows])
        print(sorted({row[0] for row in rows}))
