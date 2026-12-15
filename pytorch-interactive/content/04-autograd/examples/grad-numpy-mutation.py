import torch
x = torch.tensor([2.0, -1.0], requires_grad=True)
prediction = 2 * x
loss = prediction.square().sum()
log_values = prediction.detach().numpy().copy()
log_values[0] = 100
loss.backward()
print(loss.item())
print(x.grad.tolist())
