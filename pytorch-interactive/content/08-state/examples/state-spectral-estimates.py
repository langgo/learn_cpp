import torch
from torch import nn

def build(diagonal):
    layer = nn.Linear(2, 2, bias=False)
    with torch.no_grad():
        layer.weight.copy_(torch.diag(torch.tensor(diagonal)))
    return nn.utils.parametrizations.spectral_norm(layer).eval()

published = build([2., 0.])
with torch.no_grad():
    published.parametrizations.weight.original.copy_(torch.diag(torch.tensor([3., 2.])))
state = published.state_dict()
only_parameters = False
target = build([0., 2.])
chosen = {name: state[name] for name, _ in target.named_parameters()} if only_parameters else state
receipt = target.load_state_dict(chosen, strict=not only_parameters)
x = torch.tensor([[3., 3.], [0., 3.]])
print("原始权重一致", torch.equal(published.parametrizations.weight.original,
                                     target.parametrizations.weight.original))
print("缺少的状态数", len(receipt.missing_keys))
print("评分", target(x).tolist())
