import torch
from torch import nn

class Affine(nn.Module):
    def __init__(self, gain, offset):
        super().__init__()
        self.gain, self.offset = gain, offset

    def forward(self, x):
        return self.gain * x + self.offset

class Score(nn.Module):
    def __init__(self):
        super().__init__()
        self.calibration = Affine(2, 1)
        self.publication = Affine(1, -2)
        self.clip = nn.ReLU()

    def forward(self, x):
        return self.clip(self.publication(self.calibration(x)))

class NamedBoundary(torch.fx.Tracer):
    def is_leaf_module(self, module, qualified_name):
        return qualified_name == "calibration" or super().is_leaf_module(module, qualified_name)

source = Score()
preserve = True
graph = torch.fx.GraphModule(source, NamedBoundary().trace(source)) if preserve else torch.fx.symbolic_trace(source)
operands = [node.target for node in graph.graph.nodes if node.op == "call_module"]
x = torch.tensor([-1., 0., 2.])
print("保留的模块调用", operands)
print("结果", graph(x).tolist(), graph(x).equal(source(x)))
