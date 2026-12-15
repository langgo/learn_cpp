import torch

source = torch.tensor([1.0, 2.0], requires_grad=True)
middle = 3 * source
middle.retain_grad()
loss = middle.square().sum()
gradient, = torch.autograd.grad(loss, source, retain_graph=True)
print("探查返回、叶子、中间", gradient.tolist(), source.grad, middle.grad.tolist())
reset_middle = True
if reset_middle:
    middle.grad = None
loss.backward()
print("正式反传", source.grad.tolist(), middle.grad.tolist())
