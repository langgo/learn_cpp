import torch

frame = torch.tensor([5, 250], dtype=torch.uint8)
dark = torch.tensor([8, 10], dtype=torch.uint8)
residual = frame.to(torch.int16) - dark.to(torch.int16)
negative = torch.arange(frame.numel())[residual < 0]
print(residual.tolist(), residual.dtype)
print(negative.tolist())
