import torch


def probe():
    if not torch.set_flush_denormal(False):
        print("当前 CPU 不支持此开关")
        return
    try:
        readings = torch.tensor([2.**-126, 2.**-127], dtype=torch.float32)
        flush = False
        torch.set_flush_denormal(flush)
        calculated = readings + 0
        print("原始位", readings.view(torch.int32).tolist())
        print("计算位", calculated.view(torch.int32).tolist())
    finally:
        torch.set_flush_denormal(False)


probe()
