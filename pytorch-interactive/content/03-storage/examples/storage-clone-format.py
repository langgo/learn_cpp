import torch

tab = torch.arange(24).reshape(4, 6)
style = torch.preserve_format
for view in (tab.t(), tab[:, ::2]):
    copied = view.clone(memory_format=style)
    print(tuple(view.shape), view.stride(), copied.stride())
    print(torch.equal(view, copied))
    copied[0, 0] = -8
    print(tab[0, 0].item())
