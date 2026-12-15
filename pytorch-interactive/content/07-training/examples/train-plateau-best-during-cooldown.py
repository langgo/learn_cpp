from math import inf

import torch

weight = torch.nn.Parameter(torch.tensor(0.))
opt = torch.optim.SGD([weight], lr=.2)
schedule = torch.optim.lr_scheduler.ReduceLROnPlateau(
    opt, patience=0, factor=.5, threshold=0, cooldown=2)
during_cooldown = 0.8
for metric in (1., 1.1, during_cooldown, .9, .85):
    schedule.step(metric)
    print("指标", metric, "最佳", schedule.best,
          "下一步学习率", schedule.get_last_lr()[0],
          "剩余冷却", schedule.cooldown_counter)
assert schedule.best < inf
