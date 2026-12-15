import torch
from torch import fx
from torch.fx.subgraph_rewriter import replace_pattern


def score(signal, baseline):
    return torch.mul(signal, 2) + baseline


def audited(signal, baseline):
    scaled = torch.mul(signal, 2)
    return scaled + baseline, scaled


def combined(signal, baseline):
    return torch.add(baseline, signal, alpha=2)


entry = score
graph = fx.symbolic_trace(entry)
matches = replace_pattern(graph, score, combined)
signal = torch.tensor([2, 4])
baseline = torch.tensor([1, -1])
result = graph(signal, baseline)
torch.testing.assert_close(result, entry(signal, baseline))
print("替换次数", len(matches))
parts = result if isinstance(result, tuple) else (result,)
print("结果", [part.tolist() for part in parts])
