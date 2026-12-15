import warnings

import torch

x = torch.tensor(0., requires_grad=True)
cover_forward = True

with warnings.catch_warnings(record=True) as reported:
    warnings.simplefilter("always")
    if not cover_forward:
        loss = x.sqrt().square()
    try:
        with torch.autograd.detect_anomaly():
            if cover_forward:
                loss = x.sqrt().square()
            loss.backward()
    except RuntimeError as error:
        print("反传诊断", type(error).__name__, "NaN" if "nan" in str(error).lower() else str(error))

print("有前向栈", any("Traceback of forward call" in str(row.message) for row in reported))
