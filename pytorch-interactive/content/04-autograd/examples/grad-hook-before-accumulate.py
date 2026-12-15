import torch

weight = torch.tensor(1.0, requires_grad=True)
entries = []

def observe(incoming):
    previous = None if weight.grad is None else weight.grad.item()
    entries.append((incoming.item(), previous))

handle = weight.register_hook(observe)
try:
    loss_a, loss_b = 2 * weight, 3 * weight
    loss_a.backward()
    loss_b.backward()
finally:
    handle.remove()
print("本次梯度与已有槽", entries)
print("最终梯度", weight.grad.item())
