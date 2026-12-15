import torch

target_shape = (2, 3)
target_stride = (4, 1)
full_rows = True
if full_rows:
    backing = torch.full((2, 4), -1, dtype=torch.int16)
    model_view = backing[:, :3]
else:
    model_view = torch.empty_strided(target_shape, target_stride, dtype=torch.int16)

model_view.copy_(torch.tensor([[1, 2, 3], [4, 5, 6]], dtype=torch.int16))
print("视图", tuple(model_view.shape), model_view.stride(), model_view.tolist())
print("存储字节", model_view.untyped_storage().nbytes())
if full_rows:
    print("整行交付", backing.tolist())
