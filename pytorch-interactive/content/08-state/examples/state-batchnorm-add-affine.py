import torch
from torch import nn

old = nn.BatchNorm1d(1, affine=False, eps=0.).eval()
with torch.no_grad():
    old.running_mean.fill_(2.)
    old.running_var.fill_(4.)
saved = old.state_dict()

new = nn.BatchNorm1d(1, affine=True, eps=0.).eval()
with torch.no_grad():
    new.weight.fill_(7.)
    new.bias.fill_(9.)
load_result = new.load_state_dict(saved, strict=False)
assert load_result.missing_keys == ["weight", "bias"]
assert not load_result.unexpected_keys

affine_only = True
with torch.no_grad():
    if affine_only:
        new.weight.fill_(1.)
        new.bias.zero_()
    else:
        new.reset_parameters()
x = torch.tensor([[6.]])
print("缺键", load_result.missing_keys)
print("运行均值和方差", new.running_mean.tolist(), new.running_var.tolist())
print("评分", old(x).tolist(), new(x).tolist())
