import torch

interleaved = torch.tensor([[1., 10.], [2., 20.], [3., 30.]],
                           dtype=torch.float64)
pairs = interleaved
print("形状与步长", tuple(pairs.shape), pairs.stride())

signal = torch.view_as_complex(pairs)
print("读出的复数", signal.tolist())
signal[1] = 5 + 50j
print("源缓冲区", pairs.tolist())
