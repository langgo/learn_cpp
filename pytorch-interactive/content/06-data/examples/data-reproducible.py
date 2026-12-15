import torch
from torch.utils.data import DataLoader

dataset = torch.arange(8)


def read_order(generator):
    loader = DataLoader(dataset, batch_size=3, shuffle=True, generator=generator)
    return [index for batch in loader for index in batch.tolist()]


first_generator = torch.Generator().manual_seed(17)
second_generator = torch.Generator().manual_seed(17)
torch.rand(5)
print("same starting state:", torch.equal(first_generator.get_state(), second_generator.get_state()))
first_order = read_order(first_generator)
second_order = read_order(second_generator)

print("same order:", first_order == second_order)
print("first pass covers each index once:", sorted(first_order) == dataset.tolist())
print("second pass covers each index once:", sorted(second_order) == dataset.tolist())
print("dataset[3]:", dataset[3].item())
