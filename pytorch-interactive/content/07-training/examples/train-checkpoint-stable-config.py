import torch
from torch.utils.checkpoint import checkpoint

config = {"gain": 2.0}
x = torch.tensor(2., requires_grad=True)
gain_at_forward = config["gain"]
fixed_config = True


def score(value):
    # 对本轮保留用于前向的标量值。
    gain = gain_at_forward if fixed_config else config["gain"]
    return (gain * value).square()


result = checkpoint(score, x, use_reentrant=False)
config["gain"] = 3.0
result.backward()
print("前向", result.item())
print("梯度", x.grad.item())
