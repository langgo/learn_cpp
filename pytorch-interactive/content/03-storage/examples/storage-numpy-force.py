import torch

source = torch.tensor([1., 2.], dtype=torch.bfloat16)
array = source.to(torch.float32).numpy(force=True)
array[0] = 9.0
print(array.dtype, array.tolist())
print(source.dtype, source.tolist())
