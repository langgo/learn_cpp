import torch
from torch import nn

class ScoreModel(nn.Module):
    def __init__(self):
        super().__init__()
        layer = nn.Linear(1, 1, bias=False)
        with torch.no_grad():
            layer.weight.fill_(2)
        self.heads = nn.ModuleDict({"score": layer})

    def forward(self, x, task):
        return self.heads[task](x)

model = ScoreModel()
x = torch.ones(1, 1)
print("初始预测", model(x, "score").item())
print("状态键", list(model.state_dict()))
print("参数数量", len(list(model.parameters())))
