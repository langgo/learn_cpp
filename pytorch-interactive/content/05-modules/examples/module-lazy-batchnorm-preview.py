import torch
from torch import nn

model = nn.Sequential(nn.LazyBatchNorm1d(momentum=0.5), nn.Dropout(0.5))
model[1].eval()
before = [(module, module.training) for module in model.modules()]
read_only_preview = True
try:
    if read_only_preview:
        model.eval()
    with torch.no_grad():
        model(torch.tensor([[-9., -9.]]))
finally:
    for module, flag in before:
        module.training = flag

norm = model[0]
print("物化后的通道数", norm.num_features)
print("初始化统计", norm.running_mean.tolist(), norm.running_var.tolist(),
      int(norm.num_batches_tracked))
print("各层模式", [module.training for module in model.modules()])
print("首批输出", [list(map(lambda v: round(v, 6), row))
                    for row in model(torch.tensor([[2., 4.], [6., 8.]])).tolist()])
print("更新统计", norm.running_mean.tolist(), norm.running_var.tolist(),
      int(norm.num_batches_tracked))
