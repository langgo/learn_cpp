import torch

readings = torch.tensor([[[1., 10.], [2., 20.], [3., 30.]],
                         [[4., 40.], [5., 50.], [6., 60.]]])
time_weight = torch.tensor([1., 0., 2.])
equation = "...f,...->f"
for batch in (readings[0], readings):
    result = torch.einsum(equation, batch, time_weight)
    print(tuple(result.shape), result.tolist())
