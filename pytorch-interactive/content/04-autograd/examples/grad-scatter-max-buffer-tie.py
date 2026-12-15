import torch

groups = torch.tensor([0, 0, 2])
readings = torch.tensor([0., 0., -2.], requires_grad=True)
only_observed = True
if only_observed:
    parts = [readings[groups == group] for group in range(3)]
    scores = torch.stack([
        part.amax() if part.numel() else readings.new_zeros(())
        for part in parts
    ])
else:
    scores = torch.zeros(3).scatter_reduce(
        0, groups, readings, reduce="amax", include_self=False,
    )
scores.sum().backward()
print("各组", scores.tolist())
print("各记录梯度", [round(value, 6) for value in readings.grad.tolist()])
