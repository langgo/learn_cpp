import torch
from torch import nn

layer = nn.AdaptiveLogSoftmaxWithLoss(4, 5, cutoffs=[2], div_value=2.0)
with torch.no_grad():
    for parameter in layer.parameters():
        parameter.zero_()

feature = torch.zeros(1, 4)
target = torch.tensor([0])
training = layer(feature, target)
distribution = layer.log_prob(feature)
print("头部与词表宽度", layer.head(feature).shape[-1], distribution.shape[-1])
print("目标概率", round(training.output.exp().item(), 6))
print("整表概率", [round(value, 6) for value in distribution[0].exp().tolist()])
print("目标一致", torch.allclose(distribution[0, target], training.output))
