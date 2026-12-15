import torch
from torch import nn

class Offsets(nn.Module):
    def __init__(self, scale):
        super().__init__()
        self.register_buffer("scale", torch.tensor(scale, dtype=torch.float32))
        self.register_buffer("table", self.calculate(), persistent=False)
        self.register_load_state_dict_post_hook(self.rebuild)

    def calculate(self):
        return self.scale * torch.arange(4, dtype=self.scale.dtype, device=self.scale.device)

    def rebuild(self, module, incompatible_keys):
        self.table.copy_(self.calculate())

    def forward(self, indices):
        return self.table[indices]

source = nn.Module()
source.offsets = Offsets(3)
target = nn.Module()
target.offsets = Offsets(1)
indices = torch.tensor([3, 0, 3, 1])

saved = source.state_dict()
print(list(saved))
print("加载前", target.offsets(indices).tolist())
target.load_state_dict(saved)
print("加载后", target.offsets(indices).tolist())
