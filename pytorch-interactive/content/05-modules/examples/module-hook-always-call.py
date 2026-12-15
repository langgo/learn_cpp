import torch
from torch import nn

layer = nn.Linear(2, 1, bias=False)
with torch.no_grad():
    layer.weight.copy_(torch.tensor([[1., 2.]]))


def check(x, always_call):
    trace = []

    def enter(_layer, args):
        trace.append(("进入", list(args[0].shape)))

    def leave(_layer, _args, output):
        trace.append(("离开", output.tolist() if output is not None else "无输出"))

    entry = layer.register_forward_pre_hook(enter)
    exit_hook = layer.register_forward_hook(leave, always_call=always_call)
    try:
        result = layer(x).tolist()
    except RuntimeError as error:
        result = type(error).__name__
    finally:
        entry.remove()
        exit_hook.remove()
    print("结果", result, "日志", trace)


record_failure = True
check(torch.tensor([[2.]]), record_failure)
check(torch.tensor([[2., 3.]]), record_failure)
