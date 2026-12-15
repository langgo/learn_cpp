import torch
from torch import nn

graphs = []


def count_graph(graph, inputs):
    graphs.append(graph)
    return graph.forward


model = nn.BatchNorm1d(1, momentum=.5)
compiled = torch.compile(model, backend=count_graph, fullgraph=True)
batch = torch.tensor([[1.], [5.]])
record_eval_gradient = True
counts = []
tracked = []
linked = []
values = []
for training, record in ((False, False), (False, record_eval_gradient), (True, False), (False, False)):
    model.train(training)
    with torch.set_grad_enabled(record):
        output = compiled(batch)
    counts.append(len(graphs))
    tracked.append(model.num_batches_tracked.item())
    linked.append(output.requires_grad)
    values.append([round(value, 5) for value in output.flatten().tolist()])

print("累计图数", counts)
print("已统计批与求导标志", tracked, linked)
print("实际分数", values)
