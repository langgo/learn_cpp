import torch

def inference(w, x):
    with torch.set_grad_enabled(False):
        return w * x

with torch.enable_grad():
    w = torch.tensor(2.0, requires_grad=True)
    x = torch.tensor(3.0)
    result = inference(w, x)
    print("推理值与图", result.item(), result.requires_grad)
    print("调用后仍开启", torch.is_grad_enabled())

    later = w * x
    if later.requires_grad:
        later.backward()
    print("随后训练梯度", w.grad)
