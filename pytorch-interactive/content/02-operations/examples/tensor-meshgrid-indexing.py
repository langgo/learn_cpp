import torch

x = torch.tensor([1, 3])
y = torch.tensor([2, 6])
xx, yy = torch.meshgrid(x, y, indexing="xy")
grid = 10 * yy + xx
reference = 10 * y[:, None] + x[None, :]
print("网格", grid.tolist())
print("索引 0,1", grid[0, 1].item())
print("与广播一致", torch.equal(grid, reference))
