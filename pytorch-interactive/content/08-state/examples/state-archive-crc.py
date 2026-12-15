from io import BytesIO
from zipfile import ZipFile

import torch

compute_crc = True
file = BytesIO()
previous = torch.serialization.get_crc32_options()
try:
    torch.serialization.set_crc32_options(compute_crc)
    torch.save({"gain": torch.tensor(2.)}, file)
finally:
    torch.serialization.set_crc32_options(previous)

file.seek(0)
with ZipFile(file) as archive:
    print("独立 ZIP 检查通过", archive.testzip() is None)

file.seek(0)
print("PyTorch 读到", torch.load(file, weights_only=True)["gain"].item())
