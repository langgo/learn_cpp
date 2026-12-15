import mmap
from pathlib import Path
from tempfile import TemporaryDirectory

import torch
from torch import nn

share_pages = True
initial = torch.serialization.get_default_mmap_options()
with TemporaryDirectory() as directory:
    path = Path(directory) / "weights.pt"
    torch.save({"weight": torch.tensor([[3.]])}, path)
    option = mmap.MAP_SHARED if share_pages else mmap.MAP_PRIVATE
    # 作用域控制两次新加载，各自建立文件映射。
    with torch.serialization.set_default_mmap_options(option):
        incoming = torch.load(path, weights_only=True, mmap=True)
        observer = torch.load(path, weights_only=True, mmap=True)
    print("加载默认值恢复", torch.serialization.get_default_mmap_options() == initial)

    model = nn.Linear(1, 1, bias=False)
    model.load_state_dict(incoming, assign=True)
    with torch.no_grad():
        model.weight.fill_(11.)
    disk = torch.load(path, weights_only=True)
    print("模型、已映射读端、磁盘", model.weight.item(), observer["weight"].item(), disk["weight"].item())
