import torch

base = torch.tensor([3., 6., 9.], requires_grad=True)
update = torch.tensor([8., 4., 2.], requires_grad=True)
destinations = torch.tensor([1, 1, 2])
add_values = False

if add_values:
    output = base.index_add(0, destinations, update)
else:
    output = base.clone()
    for position, value in zip(destinations.tolist(), update):
        output[position] = value

loss = (output * torch.tensor([1., 10., 100.])).sum()
loss.backward()
print("输出与损失", output.tolist(), loss.item())
print("底值梯度", base.grad.tolist())
print("更正梯度", update.grad.tolist())
