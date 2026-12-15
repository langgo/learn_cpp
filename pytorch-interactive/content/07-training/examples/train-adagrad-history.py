import torch

parameter = torch.nn.Parameter(torch.zeros(2, dtype=torch.float64))
optimizer = torch.optim.Adagrad([parameter], lr=0.1)
first_gradient = [2., 0.]
for gradient in (first_gradient, [2., 2.]):
    before = parameter.detach().clone()
    optimizer.zero_grad()
    (parameter * parameter.new_tensor(gradient)).sum().backward()
    optimizer.step()
    square_total = optimizer.state[parameter]["sum"]
    print("平方和", square_total.tolist())
    print("本步位移", [round(v, 6) for v in (parameter - before).tolist()])
