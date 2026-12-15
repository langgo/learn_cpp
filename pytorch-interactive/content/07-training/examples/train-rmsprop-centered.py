import torch

p = torch.nn.Parameter(torch.zeros(2, dtype=torch.float64))
centered = True
optimizer = torch.optim.RMSprop([p], lr=0.1, alpha=0.5, eps=0., centered=centered)
p.grad = torch.tensor([2., -2.], dtype=torch.float64)
optimizer.step()
previous = p.detach().clone()
p.grad = torch.tensor([2., 2.], dtype=torch.float64)
optimizer.step()
state = optimizer.state[p]
print("平方移动平均", state["square_avg"].tolist())
print("带符号均值", state["grad_avg"].tolist() if centered else "未维护")
print("第二步下降", [round(v, 6) for v in (previous - p).tolist()])
