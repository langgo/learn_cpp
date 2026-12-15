import torch

edit_in_place = False
for name, square in (("平方和", True), ("直接求和", False)):
    x = torch.tensor([2., 3.], requires_grad=True)
    def scaled(gradient):
        print(name, "入站步长", gradient.stride())
        return gradient.mul_(2) if edit_in_place else gradient * 2

    handle = x.register_hook(scaled)
    try:
        (x.square() if square else x).sum().backward()
    except RuntimeError as error:
        if not edit_in_place or "single memory location" not in str(error):
            raise
        print("拒绝重叠写", type(error).__name__)
    else:
        print("梯度", x.grad.tolist())
    finally:
        handle.remove()
