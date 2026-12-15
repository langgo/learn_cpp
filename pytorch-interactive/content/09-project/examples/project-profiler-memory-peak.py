from itertools import accumulate

import torch
from torch.profiler import ProfilerActivity, profile

hold_first = False
with profile(activities=[ProfilerActivity.CPU], profile_memory=True) as probe:
    first = torch.empty(1024, dtype=torch.float32)
    if not hold_first:
        del first
    second = torch.empty(1024, dtype=torch.float32)
    del second
    if hold_first:
        del first

allocated = next(row.self_cpu_memory_usage for row in probe.key_averages()
                 if row.key == "aten::empty")
events = sorted(probe.events(), key=lambda event: event.time_range.start)
deltas = [event.self_cpu_memory_usage for event in events if event.self_cpu_memory_usage]
live = list(accumulate(deltas, initial=0))
print("累计分配", allocated)
print("存量变化", deltas)
print("跟踪片段的峰值与结束", max(live), live[-1])
