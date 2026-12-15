import torch
from torch.nn import functional as F
from torch.profiler import ProfilerActivity, profile, record_function

data = torch.tensor([[2., 4.]])
weight = torch.tensor([[2., 3.]])
in_score = True
with profile(activities=[ProfilerActivity.CPU]) as route:
    with record_function("prepare"):
        shifted = data - 1
        if not in_score:
            result = F.linear(shifted, weight)
    with record_function("score"):
        if in_score:
            result = F.linear(shifted, weight)

parents = [event.cpu_parent.name for event in route.events()
           if event.name == "aten::linear" and event.cpu_parent is not None]
print("实际分数", result.tolist())
print("linear 的直接父事件", parents)
print("阶段验收", parents == ["score"])
