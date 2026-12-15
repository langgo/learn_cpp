import torch
from torch import nn

attention = nn.MultiheadAttention(1, 1, dropout=.5, bias=False, batch_first=True)
with torch.no_grad():
    attention.in_proj_weight.fill_(1.)
    attention.out_proj.weight.fill_(1.)

training = False
attention.train(training)
query = torch.tensor([[[0.]]])
items = torch.tensor([[[2.], [4.]]])
torch.manual_seed(42)
with torch.no_grad():
    output, weights = attention(query, items, items)
print("权重", weights.flatten().tolist(), "和", weights.sum().item())
print("评分", output.item())
