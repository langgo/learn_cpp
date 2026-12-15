import torch

gain = torch.tensor(2.0, requires_grad=True)
offset = torch.tensor(1.0, requires_grad=True)
offset.grad = torch.tensor(9.0)
base = gain + offset
near = 2 * base
far = 3 * base
loss = near + far
arrivals = {}


def save(name):
    def observe(gradient):
        arrivals[name] = gradient.item()
    return observe


watched = {"gain": gain, "offset": offset, "near": near}
for name, tensor in watched.items():
    tensor.register_hook(save(name))

only_gain = True
loss.backward(inputs=[gain] if only_gain else None)
print("本轮到达", [arrivals.get(name) for name in watched])
print("叶子里的总量", gain.grad.item(), offset.grad.item())
