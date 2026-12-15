from io import BytesIO

import torch

file = BytesIO()
torch.save({"weight": torch.arange(512)}, file)
file.seek(0)
replace_archive = True
# 复用内存流，先移除旧归档，再写入新档。
if replace_archive:
    file.truncate()
torch.save({"weight": torch.tensor([42])}, file)
print("末尾与写入游标一致", len(file.getvalue()) == file.tell())

file.seek(0)
state = torch.load(file, weights_only=True)
print("从新档恢复", state["weight"].tolist())
