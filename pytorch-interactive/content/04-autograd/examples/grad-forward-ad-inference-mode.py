from contextlib import nullcontext
import warnings

import torch
from torch.autograd import forward_ad

readings = torch.tensor([-2., 1.], requires_grad=True)
direction = torch.tensor([2., -1.])
use_inference = False

with warnings.catch_warnings():
    # 只处理本机 Python 3.15 加载该兼容路径时已知的导入警告。
    warnings.filterwarnings("ignore", message=r"`torch\.jit\.script` is not supported in Python 3\.14\+.*",
                            category=FutureWarning)
    mode = torch.inference_mode if use_inference else torch.no_grad
    for label, config in (("default", nullcontext), (mode.__name__, mode)):
        with forward_ad.dual_level():
            # 将每个值与方向对应的一阶变化量一起传入。
            seeded = forward_ad.make_dual(readings, direction)
            with config():
                output = seeded.square() + 3. * seeded
            values, tangent = forward_ad.unpack_dual(output)
            print(label, values.tolist(), values.requires_grad,
                  None if tangent is None else tangent.tolist())
