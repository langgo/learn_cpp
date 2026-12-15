import torch

front = torch.tensor([1, 2])
spare = torch.tensor([[0.5, 1.5]])
front_reader, spare_reader = front, spare
swap_content = True
if swap_content:
    torch.utils.swap_tensors(front, spare)
else:
    front, spare = spare, front

print("名称与读者", front is front_reader, spare is spare_reader)
for reader in (front_reader, spare_reader):
    print(reader.dtype, tuple(reader.shape), reader.tolist())
