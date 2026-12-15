import torch

actual = torch.tensor([[3.], [3.]])
expected = torch.tensor([[3.], [3.]])
print("允许广播", torch.allclose(actual, expected))
torch.testing.assert_close(actual, expected)
print("形状、类型和数值通过")
