import math

import torch

mean = torch.tensor(3., requires_grad=True)
log_scale = torch.tensor(math.log(2), requires_grad=True)
scale = log_scale.exp()
sample = mean + scale * 2
observed = True
value = sample.detach() if observed else sample

score = torch.distributions.Normal(mean, scale).log_prob(value)
d_mean, d_log_scale = torch.autograd.grad(score, (mean, log_scale))
print("观测与对数概率", value.item(), round(score.item(), 6))
print("参数梯度", d_mean.item(), d_log_scale.item())
