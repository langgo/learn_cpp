import torch
from torch import nn


def smooth(readings, handle_single):
    signal = torch.tensor([[readings]])
    if handle_single and len(readings) == 1:
        pad = nn.ReplicationPad1d(1)
    else:
        pad = nn.ReflectionPad1d(1)
    expanded = pad(signal)
    result = nn.AvgPool1d(3, stride=1)(expanded)
    print("补边", expanded.flatten().tolist(), "分数", result.flatten().tolist())


handle_single = True
smooth([4.], handle_single)
smooth([2., 8., 2.], handle_single)
