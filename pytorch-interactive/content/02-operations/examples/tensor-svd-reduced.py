import torch

x = torch.tensor([[[4., 0.], [0., 1.], [0., 0.]],
                  [[2., 0.], [0., 5.], [0., 0.]]])
use_full = False
u, s, vh = torch.linalg.svd(x, full_matrices=use_full)
k = s.shape[-1]
restored = (u[..., :k] * s[:, None, :]) @ vh[..., :k, :]
print("U、S、Vh", tuple(u.shape), tuple(s.shape), tuple(vh.shape))
print("奇异值", s.tolist())
print("重建一致", torch.allclose(restored, x))
