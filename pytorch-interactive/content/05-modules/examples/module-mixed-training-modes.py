import torch
from torch import nn

def make_model():
    return nn.Sequential(
        nn.Sequential(nn.BatchNorm1d(1, momentum=1)),
        nn.BatchNorm1d(1, momentum=1),
    )

source = make_model()
source.train()
source[0].eval()
target = make_model()
modes = {name: module.training for name, module in source.named_modules()}
for name, mode in modes.items():
    target.get_submodule(name).train(mode)
print([module.training for module in target.modules()])
target(torch.tensor([[2.0], [4.0]]))
print([round(layer.running_mean.item(), 5) for layer in (target[0][0], target[1])])
