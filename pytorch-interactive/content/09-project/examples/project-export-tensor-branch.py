import io

import torch
from torch import nn


class Rating(nn.Module):
    def forward(self, batch):
        keep_branch = True
        if keep_branch:
            return torch.cond(batch.mean() > 0, lambda x: 2 * x + 1,
                              lambda x: x - 1, (batch,))
        return 2 * batch + 1


positive = torch.tensor([[3.], [-1.]])
package = torch.export.export(Rating(), (positive,))
stream = io.BytesIO()
torch.export.save(package, stream)
stream.seek(0)
released = torch.export.load(stream).module()
for batch in (positive, torch.tensor([[-3.], [1.]]), torch.tensor([[1.], [-1.]])):
    print("均值、结果", batch.mean().item(), released(batch).flatten().tolist())
