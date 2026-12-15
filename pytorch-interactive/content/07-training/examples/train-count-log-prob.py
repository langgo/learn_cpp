import torch

w = torch.tensor(0., dtype=torch.float64, requires_grad=True)
optimizer = torch.optim.SGD([w], lr=0.2)
hours = torch.tensor([1., 4.], dtype=w.dtype)
actual = torch.tensor([0., 6.], dtype=w.dtype)
expected = hours * w.exp()
use_poisson = True
if use_poisson:
    model = torch.distributions.Poisson(rate=expected)
else:
    model = torch.distributions.NegativeBinomial(total_count=1, logits=expected.log())

loss = -model.log_prob(actual).mean()
loss.backward()
optimizer.step()
print("期望", model.mean.tolist())
print("损失、梯度、更新值", round(loss.item(), 6), round(w.grad.item(), 6), round(w.item(), 6))
