import torch

detach_storage = True

def legacy(window):
    window[:, 0].add_(1.)
    return window.sum(dim=1)

def score(window):
    return legacy(window.clone() if detach_storage else window)

run = torch.func.functionalize(score, remove="mutations_and_views")
base = torch.tensor([[1., 99., 10.], [2., 99., 20.]])
request = base[:, ::2]
print("第一次", run(request).tolist())
print("第二次", run(request).tolist())
print("调用者的底表", base.tolist())
