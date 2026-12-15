import torch

weight = torch.tensor(1., requires_grad=True)
prediction = weight * torch.tensor([1., 2.])
panel = prediction.detach().half()

through_half = False
training_score = prediction.half().float() if through_half else prediction
loss = ((training_score - torch.tensor([1., 2.])) * 100000).sum()
loss.backward()
print("面板", panel.dtype, panel.requires_grad)
print("损失与梯度", loss.item(), weight.grad.item())
