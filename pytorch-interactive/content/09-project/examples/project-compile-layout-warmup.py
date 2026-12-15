import torch

compiled_graphs = []
def backend(graph, example):
    compiled_graphs.append(graph)
    return graph.forward

def score(x):
    return (x + 1).sum(dim=1)

run = torch.compile(score, backend=backend, dynamic=False)
normal = torch.tensor([[1., 2.], [3., 4.]])
transposed_layout = normal.T.contiguous().T
warm_both = True
run(normal)
if warm_both:
    run(transposed_layout)
before = len(compiled_graphs)
for readings in (normal, transposed_layout):
    result = run(readings)
    print("步长与分数", readings.stride(), result.tolist(),
          "测量窗新图", len(compiled_graphs) - before)
