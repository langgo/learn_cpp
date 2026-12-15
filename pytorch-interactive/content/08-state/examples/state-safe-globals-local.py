from dataclasses import dataclass
import io
from pickle import UnpicklingError

import torch


@dataclass
class InputSpec:
    scale: float


archive = io.BytesIO()
torch.save({"weight": torch.tensor(2.), "spec": InputSpec(.5)}, archive)


def read():
    archive.seek(0)
    return torch.load(archive, weights_only=True, map_location="cpu")


allow_known_class = True
with torch.serialization.safe_globals([InputSpec] if allow_known_class else []):
    state = read()
print("恢复评分", (4 * state["spec"].scale * state["weight"]).item())

try:
    read()
except UnpicklingError:
    print("退出作用域后", "再次拒绝 InputSpec")
