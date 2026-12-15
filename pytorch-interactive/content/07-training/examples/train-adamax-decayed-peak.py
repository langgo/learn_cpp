import torch


def calibrate(first):
    weight = torch.nn.Parameter(torch.tensor(0.0))
    opt = torch.optim.Adamax([weight], lr=0.5, betas=(0.0, 0.5), eps=0.0)
    for label in (first, -2.5):
        opt.zero_grad()
        loss = 0.5 * (weight - label).square()
        loss.backward()
        opt.step()
        print("梯度、分母、权重", weight.grad.item(),
              opt.state[weight]["exp_inf"].item(), weight.item())


calibrate(-8.0)
calibrate(-2.0)
