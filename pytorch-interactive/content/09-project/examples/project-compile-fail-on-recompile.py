import torch

graphs = []


def count_graph(graph, _inputs):
    graphs.append(graph)
    return graph.forward


@torch.compile(backend=count_graph, dynamic=False)
def score(readings):
    return readings.sum(dim=1)


score(torch.ones(2, 2))
rows = 2
try:
    with torch.compiler.set_stance("fail_on_recompile"):
        print("分数", score(torch.full((rows, 2), 3.)).tolist())
except RuntimeError as error:
    if "Detected recompile" not in str(error):
        raise
    print("需要新图，拒绝")
print("图数", len(graphs))
