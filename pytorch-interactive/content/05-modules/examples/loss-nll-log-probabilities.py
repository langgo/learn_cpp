import torch
from torch import nn

logits = torch.tensor([[0., 0.], [0., 2.]])
labels = torch.tensor([0, 1])
prob = logits.softmax(dim=1)
training = logits.log_softmax(dim=1)
nll = nn.NLLLoss(reduction="none")(training, labels)
ce = nn.CrossEntropyLoss(reduction="none")(logits, labels)
print("逐条损失", [round(v, 4) for v in nll.tolist()])
print("与交叉熵一致", torch.allclose(nll, ce))
print("报表类 1", [round(v, 4) for v in prob[:, 1].tolist()])
