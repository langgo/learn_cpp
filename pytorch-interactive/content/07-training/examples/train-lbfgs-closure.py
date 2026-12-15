import torch

w = torch.nn.Parameter(torch.tensor(0.0))
optimizer = torch.optim.LBFGS([w], lr=1.0, max_iter=3, line_search_fn=None)
evaluations = []

def closure():
    optimizer.zero_grad()
    loss = (w - 2).square()
    evaluations.append((w.item(), loss.item()))
    loss.backward()
    return loss

reported = optimizer.step(closure)
print("闭包调用", evaluations)
print("返回损失", reported.item())
print("更新后参数与损失", w.item(), (w - 2).square().item())
