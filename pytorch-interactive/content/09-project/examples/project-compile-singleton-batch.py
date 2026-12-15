import torch

captured = []


def inspect_graph(graph, example_inputs):
    captured.append(graph)
    return graph.forward


def scores(batch):
    return batch.sum(dim=1) + 1


predict = torch.compile(scores, backend=inspect_graph, fullgraph=True, dynamic=True)
probe_batch = 1
for size in (3, 5, probe_batch, 7):
    data = torch.ones(size, 2)
    result = predict(data)
    print("批长", size, "累计图数", len(captured), "分数正确", torch.equal(result, scores(data)))
