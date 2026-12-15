import torch


def score(values):
    return (2 * values - 1).clamp_min(0)


batch = torch.tensor([], dtype=torch.float32)
result = score(batch)
print(tuple(result.shape))
print(result.tolist())
