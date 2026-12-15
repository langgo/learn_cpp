import torch
from torch.profiler import ProfilerActivity, profile

small = torch.ones(1, 2)
large = torch.ones(3, 2)
with profile(activities=[ProfilerActivity.CPU], record_shapes=True) as run:
    small + small
    large + large

split_shapes = True
groups = run.key_averages(group_by_input_shape=split_shapes)
for event in groups:
    if event.key == "aten::add":
        print("第一个输入形状", event.input_shapes[:1], "次数", event.count)
