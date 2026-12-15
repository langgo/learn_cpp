import torch

image = torch.arange(12, dtype=torch.float32).reshape(1, 3, 2, 2)
template = torch.empty((1, 3, 2, 2), dtype=torch.float64,
                       memory_format=torch.channels_last)
set_layout = True
if set_layout:
    result = image.to(template, memory_format=torch.channels_last)
else:
    result = image.to(template)
print("布局", result.stride(), result.is_contiguous(memory_format=torch.channels_last))
print("目标属性", result.device.type, result.dtype, torch.equal(result, image))
print("再次 to", result.to(template) is result)
