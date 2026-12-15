import torch
from torch import nn

class Scores(nn.Module):
    def __init__(self):
        super().__init__()
        self.left = nn.Linear(1, 1, bias=False)
        self.right = nn.Linear(1, 1, bias=False)
        self.right.weight = self.left.weight
        with torch.no_grad():
            self.left.weight.fill_(2.)

    def forward(self, data):
        return self.left(data) + self.right(2 * data)

current = Scores()
data = torch.tensor([[1.], [2.]])
weights = {"left.weight": torch.tensor([[3.]])}
respect_tie = True
trial = torch.func.functional_call(current, weights, (data,), tie_weights=respect_tie)
print("候选输出", trial.flatten().tolist())
print("原输出", current(data).flatten().tolist(), "仍共享", current.left.weight is current.right.weight)
