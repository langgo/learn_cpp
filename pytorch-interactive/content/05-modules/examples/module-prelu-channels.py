import torch
from torch import nn

x = torch.tensor([[[-2., 3.], [-6., 1.]]])
activation = nn.PReLU(num_parameters=2)
with torch.no_grad():
    activation.weight.copy_(torch.tensor([0.25, 0.5]))

train_result = activation(x)
train_result.sum().backward()
activation.eval()
with torch.no_grad():
    eval_result = activation(x)

print("训练输出", train_result.tolist())
print("评估一致", torch.equal(train_result, eval_result))
print("斜率梯度", activation.weight.grad.tolist())
