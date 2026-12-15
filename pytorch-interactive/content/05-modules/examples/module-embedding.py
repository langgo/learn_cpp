import torch
from torch import nn

table = nn.Embedding(num_embeddings=4, embedding_dim=2)
with torch.no_grad():
    table.weight.copy_(torch.tensor([[0., 0.], [1., 10.], [2., 20.], [3., 30.]]))

ids = torch.tensor([[1, 3], [2, 1]], dtype=torch.long)
vectors = table(ids)
print(tuple(vectors.shape))
print(vectors.tolist())
