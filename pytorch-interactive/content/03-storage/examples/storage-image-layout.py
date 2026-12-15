import torch
image = torch.arange(120).reshape(2, 3, 4, 5)
laid_out = image.contiguous(memory_format=torch.channels_last)
print(tuple(laid_out.shape), laid_out.stride())
print(laid_out.is_contiguous(), laid_out.is_contiguous(memory_format=torch.channels_last))
print(laid_out[1, 2, 1, 4].item())
pixels = image[0].permute(1, 2, 0).reshape(-1, 3)
print(pixels[:2].tolist(), pixels.stride())
