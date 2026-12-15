import torch

def run(place):
    x = torch.tensor(2.0, requires_grad=True)
    square = x.square()
    line = 3 * x
    if place != "none":
        target = square if place == "branch" else x
        handle = target.register_hook(lambda incoming: incoming * 0.5)
    loss = square + line
    loss.backward()
    if place != "none":
        handle.remove()
    print(loss.item(), x.grad.item())

for site in ("none", "branch", "leaf"):
    run(site)
