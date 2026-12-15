import torch

original = torch.tensor([1., 3., 5.], requires_grad=True)
coords = torch.tensor([[0, 0, 1]])
merged = torch.sparse_coo_tensor(coords, original, (2,), check_invariants=True).coalesce()
observed = merged.values()
loss = observed.square().sum()
print("合并的值", observed.tolist())
print("损失", loss.item(), "可导", loss.requires_grad)
if loss.requires_grad:
    loss.backward()
    print("原条目梯度", original.grad.tolist())
