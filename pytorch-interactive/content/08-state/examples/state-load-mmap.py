from io import BytesIO
from pathlib import Path
from tempfile import TemporaryDirectory
import torch

with TemporaryDirectory() as directory:
    checkpoint = Path(directory) / "model.pt"
    torch.save({"weight": torch.tensor([1., 2., 3.])}, checkpoint)
    before = checkpoint.read_bytes()

    source = checkpoint
    current = torch.load(source, weights_only=True, map_location="cpu", mmap=True)
    current["weight"][0] = 9
    print("本次", current["weight"].tolist())

    again = torch.load(checkpoint, weights_only=True, map_location="cpu")
    print("重新加载", again["weight"].tolist())
    print("文件相同", checkpoint.read_bytes() == before)
