import torch
from torch import nn
from torch.fx import Interpreter, symbolic_trace


class LogScore(nn.Module):
    def __init__(self, protect):
        super().__init__()
        self.protect = protect

    def forward(self, x):
        if self.protect:
            return torch.log(torch.where(x > 0, x, 1.))
        return torch.nan_to_num(torch.log(x), nan=0., neginf=0.)


class FinitenessCheck(Interpreter):
    first_bad = None

    def run_node(self, node):
        output = super().run_node(node)
        if self.first_bad is None and isinstance(output, torch.Tensor):
            if not torch.isfinite(output).all().item():
                self.first_bad = node.name
        return output


protect_input = False
check = FinitenessCheck(symbolic_trace(LogScore(protect_input)))
result = check.run(torch.tensor([-1., 0., 1., 2.]))
print("最终", [round(v, 4) for v in result.tolist()])
print("首个非有限节点", check.first_bad)
