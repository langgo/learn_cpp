import torch
flow = torch.tensor([[-6, 8, -1], [1, -1, 0], [-2, -4, 10]])
balance = 5 + flow.cumsum(dim=1)
position = torch.arange(flow.shape[1])
end = flow.shape[1]
first = torch.where(balance < 0, position, end).amin(dim=1)
prefix = torch.cat((flow.new_zeros((3, 1)), flow.cumsum(dim=1)), dim=1)
print(torch.where(first == end, -1, first).tolist())
print((position < first[:, None]).tolist())
print((prefix[:, 3] - prefix[:, 1]).tolist())
