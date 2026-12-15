import numpy as np
import torch


class Calibrate(torch.autograd.Function):
    @staticmethod
    def forward(ctx, values):
        ctx.save_for_backward(values)
        return torch.from_numpy(np.square(values.detach().numpy()))

    @staticmethod
    def backward(ctx, incoming):
        (values,) = ctx.saved_tensors
        return incoming * (2 * values)


readings = torch.tensor([-2., 3.], requires_grad=True)
weights = torch.tensor([0.5, -2.])
result = Calibrate.apply(readings)
loss = (result * weights).sum()
loss.backward()
print("校准值与损失", result.tolist(), loss.item())
print("自定义梯度", readings.grad.tolist())

reference = readings.detach().clone().requires_grad_()
(reference.square() * weights).sum().backward()
print("原生梯度", reference.grad.tolist())
