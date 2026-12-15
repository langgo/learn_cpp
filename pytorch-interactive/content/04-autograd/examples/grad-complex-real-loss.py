import torch

w = torch.tensor(2 + 3j, dtype=torch.complex128, requires_grad=True)
target = 1 + 1j

def loss_at(value):
    error = value - target
    return error.real.square() + error.imag.square()

before = loss_at(w)
before.backward()
print("初始误差", before.item())
print("梯度", w.grad.item())

with torch.no_grad():
    w.sub_(0.25 * w.grad)
print("更新后参数", w.item())
print("更新后误差", loss_at(w).item())
