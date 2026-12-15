import torch

graphs = []
def backend(graph, inputs):
    graphs.append(graph)
    return graph.forward

def accepted(readings, cutoff):
    return readings >= cutoff

source = torch.tensor([0.25, 0.5, 0.75])
compile_score = torch.compile(accepted, backend=backend, fullgraph=True, dynamic=False)
use_tensor = True
for limit in (0.5, 0.75, 0.5):
    cutoff = torch.tensor(limit) if use_tensor else limit
    result = compile_score(source, cutoff)
    print(result.tolist(), "累计编译图", len(graphs))
