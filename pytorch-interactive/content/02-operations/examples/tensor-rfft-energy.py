import torch

waveform = torch.tensor([5., 0., 0., 0., 0.])
spectrum = torch.fft.rfft(waveform)
energy = spectrum.abs().square() / waveform.numel()
stop = -1 if waveform.numel() % 2 == 0 else None
energy[1:stop] *= 2

print("原长、单边频点数", waveform.numel(), energy.numel())
print("各频点能量", energy.tolist())
print("能量校验", energy.sum().item(), waveform.square().sum().item())
