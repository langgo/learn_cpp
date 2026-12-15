import torch
from torch import nn


class Pair(nn.Module):
    def __init__(self):
        super().__init__()
        self.left = nn.Parameter(torch.tensor(1.))
        self.right = nn.Parameter(torch.tensor(10.))


old = Pair()
opt = torch.optim.Adam([old.left, old.right], betas=(0.5, 0.75))
(old.left + 2 * old.right).backward()
opt.step()

restored = Pair()
restored.load_state_dict(old.state_dict())
next_opt = torch.optim.Adam([restored.left, restored.right], betas=(0.5, 0.75))
next_opt.load_state_dict(opt.state_dict())
print([opt.state[p]["exp_avg"].item() for p in (old.left, old.right)])
print([next_opt.state[p]["exp_avg"].item() for p in (restored.left, restored.right)])
