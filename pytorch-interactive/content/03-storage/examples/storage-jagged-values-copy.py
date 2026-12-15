import torch

source = torch.tensor([1., 2., 3.])
offsets = torch.tensor([0, 1, 3])
borrow = True
if borrow:
    packed = torch.nested.nested_tensor_from_jagged(source, offsets)
else:
    packed = torch.nested.nested_tensor([source[:1], source[1:]], layout=torch.jagged)

source[0] = 10
print("从变长张量读取", packed.values().tolist())
packed.values()[1] = 20
print("从原缓冲读取", source.tolist())
