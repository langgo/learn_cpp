import torch
from torch import nn
from torch.nn import functional as F

use_module = True

class Filter(nn.Module):
    def __init__(self):
        super().__init__()
        self.dropout = nn.Dropout(p=1.)

    def forward(self, values):
        if use_module:
            return self.dropout(values)
        return F.dropout(values, p=1., training=self.training)

traced = torch.fx.symbolic_trace(Filter().eval())
values = torch.ones(1, 2)
print("评估态", traced(values).tolist())
traced.train()
print("训练态", traced(values).tolist())
print("图中调用类型", [node.op for node in traced.graph.nodes if node.op.startswith("call")])
