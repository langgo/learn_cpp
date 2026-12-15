import torch
from torch.profiler import ProfilerActivity, profile, record_function, schedule

retain_cycles = True
counts = []


def capture(profiler):
    current = next(row.count for row in profiler.key_averages() if row.key == "score")
    counts.append(current)


with profile(activities=[ProfilerActivity.CPU],
             schedule=schedule(wait=0, warmup=1, active=2, repeat=2),
             on_trace_ready=capture, acc_events=retain_cycles) as profiler:
    for step in range(6):
        with record_function("score"):
            result = torch.tensor(step) + 1
        profiler.step()

# 回调里保留的是整数快照。累计模式用相邻快照求单窗差。
windows = [after - before for before, after in zip([0] + counts, counts)] if retain_cycles else counts
print("回调与单窗", counts, windows)
print("最后保留事件", next(row.count for row in profiler.key_averages() if row.key == "score"))
