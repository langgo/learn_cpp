import torch

isolate = True


def editable(source):
    work = source.to_dense()
    if isolate and work is source:
        work = work.clone()
    return work

for sparse in (False, True):
    original = torch.tensor([[3., 0.], [0., 7.]])
    if sparse:
        original = original.to_sparse()
    work = editable(original)
    work[0, 0] += 10
    print("布局、原值、工作值", original.layout,
          original.to_dense()[0, 0].item(), work[0, 0].item())
