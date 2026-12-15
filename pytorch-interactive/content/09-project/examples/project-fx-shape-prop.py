import operator

import torch
from torch import nn
from torch.fx import symbolic_trace
from torch.fx.passes.shape_prop import ShapeProp


class Errors(nn.Module):
    def __init__(self, add_axis):
        super().__init__()
        self.add_axis = add_axis

    def forward(self, prediction, target):
        if self.add_axis:
            target = target[:, None]
        return (prediction - target).square().mean(dim=1)


add_axis = True
graph = symbolic_trace(Errors(add_axis))
prediction = torch.tensor([[2.], [5.]])
target = torch.tensor([1., 2.])
ShapeProp(graph).propagate(prediction, target)
subtraction = next(node for node in graph.graph.nodes if node.target is operator.sub)
result = graph(prediction, target)
print("减法节点", tuple(subtraction.meta["tensor_meta"].shape))
print("误差", tuple(result.shape), result.tolist())
