import torch
from torch import nn

model = nn.Linear(2, 2).eval()
with torch.no_grad():
    model.weight.copy_(torch.tensor([[2., 0.], [-1., 1.]]))
    model.bias.copy_(torch.tensor([1., 2.]))
batch = torch.tensor([[1., 3.], [4., 2.]])
original = torch.export.export(model, (batch,))
decompose = True
# 保留原产物作数值基线，另取分解后的候选。
candidate = original.run_decompositions() if decompose else original
operators = {str(node.target) for node in candidate.graph_module.graph.nodes if node.op == "call_function"}
allowed = {"aten.permute.default", "aten.addmm.default"}
print("调用的算子", sorted(operators))
print("通过算子检查", operators <= allowed)
prediction = candidate.module()(batch)
print("候选输出相同", torch.equal(prediction, original.module()(batch)), prediction.tolist())
