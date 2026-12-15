from io import BytesIO
import torch
from torch import nn
from torch.optim.swa_utils import AveragedModel

latest = nn.Linear(1, 1, bias=False)
average = AveragedModel(latest)

def set_weight(model, value):
    with torch.no_grad():
        model.weight.fill_(value)

for value in (1.0, 3.0):
    set_weight(latest, value)
    average.update_parameters(latest)

archive = BytesIO()
torch.save({"latest": latest.state_dict(), "average": average.state_dict()}, archive)
archive.seek(0)
saved = torch.load(archive, weights_only=True)

training = nn.Linear(1, 1, bias=False)
training.load_state_dict(saved["latest"])
restored = AveragedModel(training)
restored.load_state_dict(saved["average"])
print("恢复时", training.weight.item(), restored.module.weight.item(), restored.n_averaged.item())

set_weight(training, 7.0)
restored.update_parameters(training)
print("继续平均", round(restored.module.weight.item(), 6), restored.n_averaged.item())
print("预测", round(restored(torch.tensor([[3.0]])).item(), 6))
