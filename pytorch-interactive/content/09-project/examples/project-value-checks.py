import torch

batch_sizes = torch.tensor([4, 4, 1])
torch.testing.assert_close(batch_sizes, torch.tensor([4, 4, 1]), rtol=0, atol=0)
print("批次大小核对通过")

reference = torch.tensor([0.0, 1.0])
observed = torch.tensor([0.000001, 1.000001])
matches = torch.isclose(observed, reference, rtol=0, atol=1e-5)
print("预测值逐项通过", matches.tolist())
