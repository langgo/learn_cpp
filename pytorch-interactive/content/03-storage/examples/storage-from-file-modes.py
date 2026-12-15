from pathlib import Path
from tempfile import TemporaryDirectory
import struct
import torch

with TemporaryDirectory() as folder:
    path = Path(folder) / "samples.bin"
    path.write_bytes(struct.pack("=4i", 1, 2, 3, 4))

    def mapped(shared):
        return torch.from_file(str(path), shared=shared, size=4, dtype=torch.int32)

    shared = mapped(True)
    shared[0] = 10
    print("重开共享更新", mapped(False).tolist())

    local = mapped(False)
    local[0] = 20
    print("当前试改", local.tolist())
    print("再次重开", mapped(False).tolist())
