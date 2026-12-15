import torch
from torch.profiler import ProfilerActivity, profile, record_function

features = torch.tensor([[1.0, 2.0], [3.0, 4.0]])
weights = torch.tensor([[2.0], [-1.0]])

with profile(activities=[ProfilerActivity.CPU]) as trace:
    for _ in range(2):
        with record_function("linear_forward"):
            predictions = features @ weights + 1

counts = {event.key: event.count for event in trace.key_averages()}
print("预测", predictions.flatten().tolist())
print("前向范围次数", counts["linear_forward"])
print("矩阵乘法次数", counts["aten::matmul"])
