import torch

values = torch.tensor([[1., 3.], [5., 9.]])
safe_empty = True

def reference(data, axes):
    if safe_empty and not axes:
        return data
    return data.mean(dim=axes, keepdim=True)

for axes in ((1,), ()):
    baseline = reference(values, axes)
    print("选轴、形状", axes, tuple(baseline.shape))
    print("参考值", baseline.tolist())
    print("差", (values - baseline).tolist())
