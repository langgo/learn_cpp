import torch

archive = torch.tensor([[1., 2.], [1 + 2**-10, 4.]], dtype=torch.float16)
convert = True
work = archive.float() if convert else archive
quartiles = torch.quantile(work, .25, dim=0, interpolation="linear")
print("归档", archive.dtype, archive.tolist())
print("各列 P25", quartiles.dtype, quartiles.tolist())
