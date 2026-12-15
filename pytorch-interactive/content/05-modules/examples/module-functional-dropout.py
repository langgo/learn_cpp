import torch
from torch import nn
from torch.nn import functional as F

class Scorer(nn.Module):
    def forward(self, values):
        return F.dropout(values, p=1.0, training=self.training)

model = Scorer()
values = torch.tensor([2.0, 3.0])
with torch.no_grad():
    print(model.train()(values).tolist())
    print(model.eval()(values).tolist())
