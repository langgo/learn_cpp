import torch

w = torch.nn.Parameter(torch.tensor(0.0, dtype=torch.float64))
optimizer = torch.optim.SGD([w], lr=0.1, momentum=0.9, dampening=0.5)
print("首步前有缓冲", "momentum_buffer" in optimizer.state.get(w, {}))
for step in range(2):
    optimizer.zero_grad()
    (2 * w).backward()
    optimizer.step()
    b = optimizer.state[w]["momentum_buffer"]
    print(f"{step + 1}: 梯度 {w.grad.item():.2f}，缓冲 {b.item():.2f}，参数 {w.item():.2f}")
