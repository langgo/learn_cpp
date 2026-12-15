import torch

weight = torch.nn.Parameter(torch.tensor(0.))
optimizer = torch.optim.ASGD(
    [weight], lr=0.5, lambd=0.0, alpha=0.0, t0=1.0, foreach=False,
)
for target in (2., 4., 8., 16.):
    optimizer.zero_grad()
    loss = (weight - target).square() / 2
    loss.backward()
    optimizer.step()
    print("当前、平均", weight.item(), optimizer.state[weight]["ax"].item())

average = optimizer.state[weight]["ax"].clone()
print("继续训练与发布", 2 * weight.item(), 2 * average.item())
