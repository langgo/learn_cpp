import torch

logits = torch.tensor([[0., 0.], [0., 2.]])
probability = logits.softmax(dim=1)
print([[round(v, 3) for v in row] for row in probability.tolist()])
print([round(v, 3) for v in probability.sum(dim=1).tolist()])
