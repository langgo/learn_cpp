import torch

def quarter(grad):
    print("缩放收到", grad.item())
    return grad / 4

def limit(grad):
    print("限幅收到", grad.item())
    return grad.clamp(-2, 2)

x = torch.tensor(2., requires_grad=True)
transforms = (quarter, limit)
handles = [x.register_hook(change) for change in transforms]
x.square().backward()
print("累积结果", x.grad.item())
for handle in handles:
    handle.remove()
