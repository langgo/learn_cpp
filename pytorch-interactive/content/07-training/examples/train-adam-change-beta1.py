import torch
from torch import nn

gain = nn.Parameter(torch.tensor(0., dtype=torch.float64))
optimizer = torch.optim.Adam([gain], lr=.125, betas=(.5, .5), eps=0.)
change_beta = True

for step in (1, 2):
    optimizer.zero_grad()
    gain.backward()
    if step == 2 and change_beta:
        # 参数组改成新系数，旧状态仍由同一 optimizer 保存。
        optimizer.param_groups[0]["betas"] = (.25, .5)
    optimizer.step()
    state = optimizer.state[gain]
    print(step, f'{state["exp_avg"].item():.6f}',
          f'{state["exp_avg_sq"].item():.6f}', f'{gain.item():.6f}')
