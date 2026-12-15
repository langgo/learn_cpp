import torch
from torch import nn

class Scoring(nn.Module):
    def __init__(self, use_layer):
        super().__init__()
        self.activation = nn.ReLU()
        self.use_layer = use_layer

    def forward(self, x):
        if self.use_layer:
            return self.activation(x)
        return torch.relu(x)

function_only = False
for use_layer in (True, False):
    traced = torch.fx.symbolic_trace(Scoring(use_layer))
    active = [node for node in traced.graph.nodes if node.op.startswith("call_")]
    found = any(node.op == "call_function" and node.target is torch.relu for node in active)
    if not function_only:
        found |= any(node.op == "call_module" and
                     isinstance(traced.get_submodule(node.target), nn.ReLU)
                     for node in active)

    print("节点与检查", [node.op for node in active], found)
    print("实际输出", traced(torch.tensor([-2., 1.])).tolist())
