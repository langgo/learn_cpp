import torch

log_likelihood = torch.tensor([-1000., -1001.], dtype=torch.float64, requires_grad=True)
prior = torch.tensor([0.25, 0.75], dtype=torch.float64)
stable = True
combined = log_likelihood + prior.log()
if stable:
    score = combined.logsumexp(dim=0)
else:
    score = (prior * log_likelihood.exp()).sum().log()

print("总对数似然", round(score.item(), 6))
if stable:
    score.backward()
    print("各路梯度", [round(v, 6) for v in log_likelihood.grad.tolist()])
    print("梯度和", round(log_likelihood.grad.sum().item(), 6))
