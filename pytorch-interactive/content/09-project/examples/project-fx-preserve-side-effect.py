import torch
from torch import fx, nn


class Meter(nn.Module):
    def __init__(self):
        super().__init__()
        self.register_buffer("seen", torch.zeros((), dtype=torch.long))

    def forward(self, x):
        self.seen.add_(1)
        return x


class Score(nn.Module):
    def __init__(self):
        super().__init__()
        self.meter = Meter()

    def forward(self, x):
        self.meter(x)
        x.square()
        return x + 1


class TraceMeter(fx.Tracer):
    def is_leaf_module(self, module, name):
        return isinstance(module, Meter) or super().is_leaf_module(module, name)


original = Score()
program = fx.GraphModule(original, TraceMeter().trace(original))
keep_meter = True


def used_for_effect(node):
    return node.is_impure() or (node.op == "call_module" and node.target == "meter")


# 自定义计量节点虽然无输出消费者，仍更新缓冲。
policy = used_for_effect if keep_meter else None
program.graph.eliminate_dead_code(is_impure_node=policy)
program.graph.lint()
program.recompile()
print("剩余调用目标", [node.target for node in program.graph.nodes if node.op == "call_module"])
print("公开结果", [program(torch.tensor([number])).item() for number in (2., 4.)])
print("计量数", program.meter.seen.item() if keep_meter else original.meter.seen.item())
