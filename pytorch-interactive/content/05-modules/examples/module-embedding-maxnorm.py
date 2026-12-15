import torch
from torch import nn

original = torch.tensor([[3.0, 4.0], [0.0, 6.0], [0.0, 0.0]])
indices = torch.tensor([0, 2])
layer = nn.Embedding.from_pretrained(original.clone(), max_norm=1.0)
output_only = nn.Embedding.from_pretrained(original.clone())

with torch.inference_mode():
    predicted = layer(indices)
    selected = output_only(indices)
    norm = selected.norm(dim=-1, keepdim=True)
    normalized = selected / norm.clamp_min(1)
    print("两种输出一致", torch.allclose(predicted, normalized))
print("改写行", (~(layer.weight == original).all(dim=1)).tolist())
print("只限制输出", [[round(value, 2) for value in row] for row in normalized.tolist()],
      torch.equal(output_only.weight, original))
