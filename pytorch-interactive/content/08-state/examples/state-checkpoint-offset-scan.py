from pathlib import Path
import struct
from tempfile import TemporaryDirectory

import torch
from torch._subclasses.fake_tensor import FakeTensorMode

real_layout = True
with TemporaryDirectory() as directory:
    path = Path(directory) / "sample.pt"
    base = torch.arange(24, dtype=torch.float32).reshape(4, 6)
    torch.save({"base": base, "audit": base[1::2, 1::2].T}, path)
    with FakeTensorMode():
        meta = torch.load(path, weights_only=True, map_location="cpu")
    audit = meta["audit"]
    origin = audit.untyped_storage()._checkpoint_offset
    row_step, col_step = audit.stride() if real_layout else (audit.shape[1], 1)
    item = audit.element_size()

    # 文件起点是存储记录的位置，Tensor 偏移和步长先以元素为单位计算。
    offsets = [[item * (audit.storage_offset() + row*row_step + col*col_step)
                for col in range(audit.shape[1])] for row in range(audit.shape[0])]
    values = []
    with path.open("rb") as reader:
        for row in offsets:
            readings = []
            for relative in row:
                reader.seek(origin + relative)
                (value,) = struct.unpack("<f", reader.read(item))
                readings.append(value)
            values.append(readings)
    print("与底表共享文件起点", origin == meta["base"].untyped_storage()._checkpoint_offset)
    print("相对字节偏移", offsets)
    print("巡检数值", values)
