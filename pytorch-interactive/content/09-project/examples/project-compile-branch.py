import torch


def choose(values):
    positive = values.sum() > 0
    return torch.where(positive, values * 2, values - 1)


compiled = torch.compile(choose, backend="eager", fullgraph=True)
for values in (torch.tensor([1., 2.]), torch.tensor([-2., 1.])):
    print(compiled(values).tolist())
