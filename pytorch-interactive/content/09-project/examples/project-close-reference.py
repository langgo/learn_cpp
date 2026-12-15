import torch

actual = torch.tensor([90.0, 110.0, float("nan")])
reference = torch.tensor([100.0, 100.0, float("nan")])
print(torch.isclose(actual, reference, rtol=0.1, atol=0.005).tolist())
print(torch.isclose(reference, actual, rtol=0.1, atol=0.005).tolist())

same_missing = torch.isclose(actual, reference, rtol=0.1, atol=0.005, equal_nan=False)
print("对齐的缺测位置", same_missing[-1].item())
