from io import BytesIO
import torch
from torch import nn

class Calibrator(nn.Module):
    def __init__(self, weight):
        super().__init__()
        self.weight = nn.Parameter(torch.tensor(float(weight)))

    def forward(self, x):
        return x * self.weight + 1

# 只转换这段代码刚创建的、来源已知的本地示例。
legacy = BytesIO()
torch.save(Calibrator(3), legacy)
legacy.seek(0)
original = torch.load(legacy, weights_only=False)

portable = BytesIO()
torch.save(original.state_dict(), portable)
portable.seek(0)
restored = Calibrator(0)
restored.load_state_dict(torch.load(portable, weights_only=True, map_location="cpu"))

with torch.inference_mode():
    x = torch.tensor(2.0)
    print("原输出", original.eval()(x).item())
    print("新输出", restored.eval()(x).item())
    print("参数键", list(restored.state_dict()))
