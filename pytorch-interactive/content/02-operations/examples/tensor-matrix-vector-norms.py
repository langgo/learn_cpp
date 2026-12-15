import torch

images = torch.tensor([[[3., 0.], [0., 4.]], [[0., 0.], [0., 8.]]])
use_spectral = False
if use_spectral:
    norms = torch.linalg.norm(images, ord=2, dim=(-2, -1))
else:
    norms = torch.linalg.vector_norm(images, ord=2, dim=(-2, -1))

print("幅度", norms.tolist())
print("告警", (norms > 4.5).tolist())
