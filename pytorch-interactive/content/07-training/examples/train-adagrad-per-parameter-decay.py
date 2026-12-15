import torch

a = torch.tensor(0., dtype=torch.float64, requires_grad=True)
b = torch.tensor(0., dtype=torch.float64, requires_grad=True)
missing = True
opt = torch.optim.Adagrad([a, b], lr=1., lr_decay=1., eps=0.)
for g, h in ((3., 5.), (4., None if missing else 0.), (12., 12.)):
    a.grad = a.new_tensor(g)
    b.grad = b.new_tensor(h) if h is not None else None
    before = [p.item() for p in (a, b)]
    opt.step()

print("步号", [int(opt.state[p]["step"].item()) for p in (a, b)])
print("平方账", [opt.state[p]["sum"].item() for p in (a, b)])
print("第三批减量", [round(old - p.item(), 6) for old, p in zip(before, (a, b))])
