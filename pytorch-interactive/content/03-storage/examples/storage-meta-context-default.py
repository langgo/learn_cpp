import numpy as np
import torch

raw = np.array([[2., 4.]], dtype=np.float32)
use_template = True
with torch.device("meta"):
    readings = torch.from_numpy(raw)
    work = (
        torch.empty_like(readings)
        if use_template
        else torch.empty(readings.shape, dtype=readings.dtype)
    )
    print("输入和工作区", readings.device, work.device)
    if work.device.type == "cpu":
        torch.add(readings, 1, out=work)
        print("工作值", work.tolist())

print("采集值", raw.tolist())
