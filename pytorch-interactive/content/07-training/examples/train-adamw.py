import torch

weight = torch.tensor(2., requires_grad=True)
optimizer = torch.optim.AdamW([weight], lr=0.1, weight_decay=0.0)
for _ in range(2):
    optimizer.zero_grad(set_to_none=True)
    loss = weight * 2
    loss.backward()
    optimizer.step()

state = optimizer.state[weight]
print(int(state["step"].item()))
print(sorted(state))
print(round(weight.item(), 3))
