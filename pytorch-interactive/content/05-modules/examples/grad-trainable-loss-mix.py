import torch

def gradients(make_objective):
    x = torch.tensor(2.0, requires_grad=True)
    logits = torch.zeros(2, requires_grad=True)
    losses = torch.stack((x.square(), (x - 1).square()))
    weights = logits.softmax(0)
    if make_objective:
        (losses * weights).sum().backward()
    else:
        losses.backward(weights)
    return x.grad.item(), None if logits.grad is None else logits.grad.tolist()

print(gradients(False))
print(gradients(True))
