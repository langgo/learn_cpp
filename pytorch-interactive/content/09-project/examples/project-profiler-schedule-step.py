import torch
from torch.profiler import ProfilerActivity, profile, record_function, schedule

traces = []
def capture(current):
    names = [event.key for event in current.key_averages()
             if event.key.startswith("batch_")]
    traces.append(sorted(names))

source = torch.tensor([1., 2.])
step_after_batch = True
with profile(activities=[ProfilerActivity.CPU],
             schedule=schedule(wait=1, warmup=1, active=2, repeat=1),
             on_trace_ready=capture) as probe:
    for index in range(4):
        with record_function(f"batch_{index}"):
            output = source + index
        if step_after_batch:
            probe.step()
    if not step_after_batch:
        probe.step()

print("计算结果", output.tolist())
print("正式采集", traces)
