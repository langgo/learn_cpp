import torch

def score(x):
    first = x.square()
    stop_second = False
    if stop_second:
        with torch.no_grad():
            second = x.square()
    else:
        second = x.square()
    return first + second

x = torch.tensor(3.)
differentiate = torch.func.grad(score)
with torch.no_grad():
    print("普通值", score(x).item())
    print("变换梯度", differentiate(x).item())
