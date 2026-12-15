import torch

x = torch.tensor([1., 2.])


def evaluate(gain):
    prediction = gain * x
    loss = (prediction - x).square().mean()
    return loss, prediction


has_aux = True
run = torch.func.grad(evaluate, has_aux=has_aux)
gradient, prediction = run(torch.tensor(2.))
print("梯度", gradient.item())
print("同次预测", prediction.tolist())
