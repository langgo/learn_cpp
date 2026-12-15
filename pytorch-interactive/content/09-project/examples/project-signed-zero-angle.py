import math

import torch

x = torch.tensor([-1., -1.])
y = torch.tensor([0., -0.])
normalize_zero = False
value = y.abs() if normalize_zero else y

angles = torch.atan2(value, x)
torch.testing.assert_close(value, y, rtol=0, atol=0)
print("旧数值检查通过", True)
print("角度", [round(v, 6) for v in angles.tolist()])
expected = torch.tensor([math.pi, -math.pi])
print("入口通过", torch.isclose(angles, expected).all().item())
