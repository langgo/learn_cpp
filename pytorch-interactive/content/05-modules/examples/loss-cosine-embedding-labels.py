import torch
from torch import nn

left = torch.tensor([[1., 0.], [1., 0.], [1., 0.]])
right = torch.tensor([[0., 1.], [1., 0.], [0., 1.]])
marked = torch.tensor([1, 0, 0])
target = 2 * marked - 1
criterion = nn.CosineEmbeddingLoss(margin=0.25, reduction="none")
result = criterion(left, right, target)
print("传入标签", target.tolist())
print("逐对损失", result.tolist())
