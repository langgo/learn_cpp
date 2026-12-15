import torch
from torch import nn
from torch.nn import functional as F
from torch.fx import symbolic_trace


class Model(nn.Module):
    def __init__(self):
        super().__init__()
        self.head = nn.Linear(1, 1, bias=False)

    def forward(self, x):
        return self.head(x)


model = symbolic_trace(Model())
with torch.no_grad():
    model.head.weight.fill_(2)
use_snapshot = False
if use_snapshot:
    model.register_buffer("old_weight", model.head.weight.detach().clone(), persistent=False)

graph = model.graph
call = next(node for node in graph.nodes if node.op == "call_module")
with graph.inserting_before(call):
    weight = graph.get_attr("old_weight" if use_snapshot else "head.weight")
    linear = graph.call_function(F.linear, (call.args[0], weight))
call.replace_all_uses_with(linear)
graph.erase_node(call)
graph.lint()
model.recompile()

x = torch.tensor([[3.]])
print("原档", model(x).item())
print("状态键", list(model.state_dict()))
model.load_state_dict({"head.weight": torch.tensor([[4.]])}, strict=True)
print("新档", model(x).item())
