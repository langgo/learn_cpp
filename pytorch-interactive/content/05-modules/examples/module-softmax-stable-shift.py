import torch

logits = torch.tensor([[1000., 1001.], [1003., 1000.]])
shift = True
if shift:
    values = logits - logits.amax(dim=-1, keepdim=True)
else:
    values = logits

exponents = values.exp()
probabilities = exponents / exponents.sum(dim=-1, keepdim=True)
reference = torch.softmax(logits, dim=-1)
print("概率", [[round(value, 6) for value in row] for row in probabilities.tolist()])
print("有限", bool(probabilities.isfinite().all()))
print("同官方算子", torch.allclose(probabilities, reference))
