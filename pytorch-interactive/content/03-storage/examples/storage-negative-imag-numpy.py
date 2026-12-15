import torch

source = torch.tensor([1 + 2j, 3 - 4j], dtype=torch.complex64)
reading = source.conj().imag
print("虚部", reading.dtype, reading.is_neg(), reading.tolist())

make_snapshot = True
# 解析延迟的取负，然后明确复制，让 NumPy 数组独立。
array = reading.resolve_neg().numpy().copy() if make_snapshot else reading.numpy()
array[0] = 9
source.imag[1] = 7
print("原虚部", source.imag.tolist())
print("共享读数", reading.tolist())
print("独立数组", array.tolist())
