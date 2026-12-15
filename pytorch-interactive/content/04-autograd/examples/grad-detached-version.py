import torch

for square in (True, False):
    x = torch.tensor([2.0, 3.0], requires_grad=True)
    loss = (x.square() if square else 3 * x).sum()
    alias = x.detach()
    alias.add_(1)
    print(loss.item(), x.tolist())
    try:
        loss.backward()
    except RuntimeError as error:
        if "version" not in str(error):
            raise
        print("反传发现保存值被改写")
    else:
        print(x.grad.tolist())
