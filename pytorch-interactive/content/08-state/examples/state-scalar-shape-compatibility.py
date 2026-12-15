import torch
from torch import nn


class Scaling(nn.Module):
    def __init__(self):
        super().__init__()
        self.gain = nn.Parameter(torch.tensor(1.))

    def forward(self, sample):
        return self.gain * sample


model = Scaling()
check_size = True
for gain in (torch.tensor([9.]), torch.tensor([10., 8.])):
    print("来源形状", tuple(gain.shape))
    try:
        if check_size:
            if gain.shape not in ((), (1,)):
                raise ValueError("增益档只允许标量或单格向量")
            gain = gain.reshape(())
        model.load_state_dict({"gain": gain}, strict=True)
        print("送入严格加载的形状", tuple(gain.shape))
    except (ValueError, RuntimeError) as error:
        print("拒绝", type(error).__name__)
    print("参数形状与评分", tuple(model.gain.shape), model(torch.tensor(2.)).item())
