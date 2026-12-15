import torch

def scores(a, b):
    return torch.stack((a + 2 * b, 3 * a - b))

point = (torch.tensor(2.0), torch.tensor(3.0))
direction = (torch.tensor(1.0), torch.tensor(-4.0))
values, rates = torch.func.jvp(scores, point, direction)
print("评分", values.tolist())
print("变化率", rates.tolist())

_, total_rate = torch.func.jvp(lambda a, b: scores(a, b).sum(), point, direction)
print("合计变化率", total_rate.item())
