import torch

expected = torch.tensor([16777216, 16777217, 16777218])
keep_integers = True
actual = expected.clone() if keep_integers else expected.float()
valid_type = actual.dtype == torch.int64 and actual.device.type == "cpu"

print("equal", torch.equal(actual, expected))
print("转回 int64 后的位置差", (actual.long() - expected).tolist())
print("归档检查", valid_type and torch.equal(actual, expected))
