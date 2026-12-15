import torch
from torch import nn

parameters = [nn.Parameter(torch.tensor(1.)), nn.Parameter(torch.tensor(1.))]
optimizers = [torch.optim.SGD([p], lr=.25) for p in parameters]
schedules = [torch.optim.lr_scheduler.StepLR(opt, step_size=1, gamma=.5) for opt in optimizers]
scaler = torch.amp.GradScaler("cpu", init_scale=4., growth_interval=10)
stepped = set()
only_real_steps = True

def mark(index):
    def record(_optimizer, _args, _kwargs):
        stepped.add(index)
    return record


handles = [opt.register_step_post_hook(mark(i)) for i, opt in enumerate(optimizers)]
try:
    for gradients in ((2., float("inf")), (float("inf"), 4.)):
        stepped.clear()
        for opt in optimizers:
            opt.zero_grad(set_to_none=True)
        for p, grad in zip(parameters, gradients):
            scaler.scale(p * grad).backward()
        returns = [scaler.step(opt) for opt in optimizers]
        for i, schedule in enumerate(schedules):
            if i in stepped or not only_real_steps:
                schedule.step()
        scaler.update()
        print("更新组与返回值", sorted(stepped), returns)
        print("参数", [p.item() for p in parameters])
        print("下轮学习率和倍率", [opt.param_groups[0]["lr"] for opt in optimizers], scaler.get_scale())
finally:
    for handle in handles:
        handle.remove()
