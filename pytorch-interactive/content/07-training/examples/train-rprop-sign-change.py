import torch

p = torch.nn.Parameter(torch.zeros(2, dtype=torch.float64))
optimizer = torch.optim.Rprop([p], lr=0.1, etas=(0.5, 1.2))
second = [-1., 8.]

for step, slopes in enumerate(([2., 2.], second, [-2., 8.]), 1):
    optimizer.zero_grad()
    (p * p.new_tensor(slopes)).sum().backward()
    optimizer.step()
    length = optimizer.state[p]["step_size"]
    print(step, "参数", [round(v, 6) for v in p.tolist()],
          "各项步长", [round(v, 6) for v in length.tolist()])
