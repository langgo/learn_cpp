import torch

wave = torch.tensor([[1., 2., 3., 4., 5.]])
spectrum = torch.fft.rfft(wave)
saved = spectrum.clone()
saved[:, 0] = 0
keep_length = True
restored = torch.fft.irfft(saved, n=wave.shape[-1] if keep_length else None)

print("频点数、时域长度", spectrum.shape[-1], restored.shape[-1])
print("去均值", [round(x, 5) for x in restored[0].tolist()])
print("原 DC 项", spectrum[0, 0].item())
