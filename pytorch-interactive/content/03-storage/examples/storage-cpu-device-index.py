import torch

normalize = True
for configured in ("cpu", "cpu:0"):
    available = torch.tensor([10., 20.], device="cpu")
    requested = torch.device(configured)
    target = torch.device("cpu") if normalize and requested.type == "cpu" else requested
    work = available.to(target)
    work[0] = 99
    print(configured, work.device, work.data_ptr() == available.data_ptr(), available.tolist())
