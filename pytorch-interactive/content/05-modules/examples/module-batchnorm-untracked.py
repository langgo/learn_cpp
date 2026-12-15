import torch
from torch import nn

tracked = nn.BatchNorm1d(1, affine=False, momentum=1.0)
tracked(torch.tensor([[0.0], [2.0]]))
tracked.eval()

untracked = nn.BatchNorm1d(1, affine=False, track_running_stats=False)
untracked.eval()

batches = [torch.tensor([[1.0], [3.0]]), torch.tensor([[1.0], [-1.0]])]
with torch.no_grad():
    print([round(tracked(batch)[0].item(), 4) for batch in batches])
    print([round(untracked(batch)[0].item(), 4) for batch in batches])
