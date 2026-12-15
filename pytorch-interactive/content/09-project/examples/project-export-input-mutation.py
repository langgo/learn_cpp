import torch
from torch import nn


class Score(nn.Module):
    def forward(self, workspace):
        workspace.add_(1)
        return workspace * 2


sample = torch.tensor([2., 5.])
program = torch.export.export(Score(), (sample,)).run_decompositions()
kinds = [entry.kind.name for entry in program.graph_signature.output_specs]
print("内部输出含义", kinds)
work = sample.clone()
run = program.module()
result = run(work)
parts = result if isinstance(result, tuple) else (result,)
print("返回", [part.tolist() for part in parts])
print("调用方工作区", work.tolist())
