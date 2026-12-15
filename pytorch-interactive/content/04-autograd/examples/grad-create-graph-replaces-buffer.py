import torch

weight = torch.tensor(2., requires_grad=True)
(3. * weight).backward()
observer = weight.grad
snapshot = observer.detach().clone()
track_gradient = False
try:
    weight.pow(3).backward(create_graph=track_gradient)
    print("旧引用和当前梯度", observer.item(), weight.grad.item(),
          observer is weight.grad)
    print("快照和求导标记", snapshot.item(), weight.grad.requires_grad)
    if track_gradient:
        curvature, = torch.autograd.grad(weight.grad, weight)
        print("曲率", curvature.item())
finally:
    weight.grad = None
