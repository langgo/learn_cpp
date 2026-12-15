import torch

p = torch.nn.Parameter(torch.tensor(0., dtype=torch.float64))
opt = torch.optim.RAdam([p], lr=0.125, betas=(0., 0.9), eps=0.)
steps = 6
for step in range(1, steps + 1):
    before = p.item()
    p.grad = torch.full_like(p, 2.)
    opt.step()
    square_average = opt.state[p]["exp_avg_sq"].item()
    print(f"{step} {before - p.item():.6f} {square_average:.6f}")
