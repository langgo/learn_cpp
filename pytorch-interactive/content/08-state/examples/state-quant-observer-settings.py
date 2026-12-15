from io import BytesIO

import torch
from torch.ao.quantization.observer import MinMaxObserver

def create(maximum):
    return MinMaxObserver(dtype=torch.quint8, qscheme=torch.per_tensor_affine,
                          quant_min=0, quant_max=maximum)

training = create(15)
training(torch.tensor([2., 6.]))
file = BytesIO()
torch.save({"stats": training.state_dict(), "maximum": 15}, file)
file.seek(0)
saved = torch.load(file, weights_only=True)

restore_range = True
maximum = saved["maximum"] if restore_range else 255
observer = create(maximum)
observer.load_state_dict(saved["stats"], strict=True)
observer(torch.tensor([-2., 2.]))
scale, zero = observer.calculate_qparams()
codes = (torch.tensor([-2., 0., 1., 6.]) / scale).round().add(zero).clamp(0, maximum)
print("校准区间", observer.min_val.item(), observer.max_val.item())
print("步长、零点", round(scale.item(), 6), zero.item())
print("编码", codes.to(torch.int64).tolist())
