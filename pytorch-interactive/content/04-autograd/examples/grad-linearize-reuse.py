import torch


def score(x):
    return x.square()


point = torch.tensor(2.0)
direction = torch.tensor(1.0)
value, response = torch.func.linearize(score, point)
print("分数", value.item())
print("两个方向", response(direction).item(), response(-direction).item())
print("实际走一格的差", (score(point + direction) - value).item())
