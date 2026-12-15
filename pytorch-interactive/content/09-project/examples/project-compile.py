import torch


def predict(features, weights):
    return features @ weights + 1


features = torch.tensor([[1.0, 2.0], [3.0, 4.0]])
weights = torch.tensor([[2.0], [-1.0]])
compiled_predict = torch.compile(predict, backend="eager", fullgraph=True)

expected = predict(features, weights)
first = compiled_predict(features, weights)
shifted = features + 1
later = compiled_predict(shifted, weights)

torch.testing.assert_close(first, expected)
torch.testing.assert_close(later, predict(shifted, weights))
print("首次结果", first.flatten().tolist())
print("换输入后", later.flatten().tolist())
