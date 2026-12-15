import torch
history = torch.tensor([10, 20, 30, 40])
observer = history
history[1:].copy_(history[:-1].clone())
history[0] = 99
print(observer.tolist())
print(observer is history)
