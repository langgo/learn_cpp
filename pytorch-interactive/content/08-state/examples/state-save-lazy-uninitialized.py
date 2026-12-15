from io import BytesIO

import torch
from torch import nn
from torch.nn.parameter import UninitializedParameter

source = nn.LazyLinear(1)
warm = False
if warm:
    # 只在保存前用两列输入确定参数宽度。
    with torch.no_grad():
        source(torch.ones(1, 2))

file = BytesIO()
torch.save(source.state_dict(), file)
file.seek(0)
with torch.serialization.safe_globals([UninitializedParameter]):
    state = torch.load(file, weights_only=True)

for width in (2, 3):
    restored = nn.LazyLinear(1)
    restored.load_state_dict(state, strict=True)
    print("加载后仍有占位", restored.has_uninitialized_params())
    try:
        with torch.no_grad():
            restored(torch.ones(1, width))
    except AssertionError:
        print("拒绝输入宽度", width)
    else:
        print("实际权重形状", tuple(restored.weight.shape))
