import torch

channels = 1
image = torch.arange(6 * channels).reshape(1, channels, 2, 3)
layout = torch.channels_last
maybe = image.contiguous(memory_format=layout)
print("两种连续性", maybe.is_contiguous(), maybe.is_contiguous(memory_format=layout))
print("原调用的实际步长", maybe.stride())

explicit = image.to(memory_format=layout)
print("指定格式的步长", explicit.stride())
print("同形且同值", torch.equal(explicit, image))
