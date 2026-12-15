import torch
from torch import fx, nn


class Score(nn.Module):
    def forward(self, temperature):
        raw = (temperature - 8) * 2
        return {"public": raw, "audit": raw}


model = fx.symbolic_trace(Score())
inputs = torch.tensor([5., 8., 10.])
old = model(inputs)
graph = model.graph
output = next(node for node in graph.nodes if node.op == "output")
routes = output.args[0]
with graph.inserting_before(output):
    capped = graph.call_function(torch.relu, args=(routes["public"],))
output.args = ({**routes, "public": capped},)
graph.lint()
refresh_code = True
if refresh_code:
    # 让当前模块的 forward 根据改完的图重新生成。
    model.recompile()
current = model(inputs)
print("旧公开值", old["public"].tolist())
print("当前公开值", current["public"].tolist())
print("当前审计值", current["audit"].tolist())
