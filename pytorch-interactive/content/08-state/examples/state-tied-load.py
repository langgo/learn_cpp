import torch
from torch import nn

class TwoHeads(nn.Module):
    def __init__(self):
        super().__init__()
        self.left = nn.Linear(1, 1, bias=False)
        self.right = nn.Linear(1, 1, bias=False)
        self.right.weight = self.left.weight

    def forward(self, x):
        return self.left(x), self.right(x)

def checked_load(model, state):
    if not torch.equal(state["left.weight"], state["right.weight"]):
        raise ValueError("共享权重的两个来源值冲突")
    model.load_state_dict(state, strict=True)

conflict = {"left.weight": torch.tensor([[2.0]]), "right.weight": torch.tensor([[5.0]])}
probe = TwoHeads()
probe.load_state_dict(conflict, strict=True)
print("直接加载", probe.left.weight.item(), probe.right.weight.item())
print("仍然共享", probe.left.weight is probe.right.weight)

source = {"left.weight": torch.tensor([[3.0]]), "right.weight": torch.tensor([[3.0]])}
model = TwoHeads()
checked_load(model, source)
optimizer = torch.optim.SGD(model.parameters(), lr=0.25)
model.left(torch.ones(1, 1)).sum().backward()
optimizer.step()
print("共享更新", [value.item() for value in model(torch.ones(1, 1))])
