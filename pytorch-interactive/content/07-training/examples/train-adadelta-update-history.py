import math
import torch

late_gradient = False
previous = [0., math.sqrt(2.)] if late_gradient else [2., 0.]
value = torch.tensor(0., dtype=torch.float64, requires_grad=True)
opt = torch.optim.Adadelta([value], lr=1., rho=0.5, eps=1.)

def step(gradient):
    opt.zero_grad()
    (value * gradient).backward()
    opt.step()

for gradient in previous:
    step(gradient)
history = opt.state[value]
print("之前的 square_avg、acc_delta",
      round(history["square_avg"].item(), 6), round(history["acc_delta"].item(), 6))
before = value.item()
step(1.)
print("本步参数下降量", round(before - value.item(), 6))
