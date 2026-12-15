from io import BytesIO

import torch
from torch import nn
from torch.optim.swa_utils import AveragedModel

class Report(nn.Module):
    def __init__(self):
        super().__init__()
        self.weight = nn.Parameter(torch.tensor(2.))
        self.register_buffer("reading", torch.tensor(3.))


source = Report()
average = AveragedModel(source, use_buffers=True)
average.update_parameters(source)
archive = BytesIO()
torch.save({"state": average.state_dict(), "use_buffers": average.use_buffers}, archive)
archive.seek(0)
saved = torch.load(archive, weights_only=True, map_location="cpu")
use_saved_policy = True
restored = AveragedModel(source, use_buffers=saved["use_buffers"] if use_saved_policy else False)
restored.load_state_dict(saved["state"])
with torch.no_grad():
    source.weight.fill_(7.)
    source.reading.fill_(7.)
restored.update_parameters(source)
print("权重、缓冲、计数", restored.module.weight.item(),
      restored.module.reading.item(), restored.n_averaged.item())
