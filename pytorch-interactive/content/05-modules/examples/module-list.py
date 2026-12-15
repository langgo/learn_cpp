from torch import nn

model = nn.Module()
model.layers = nn.ModuleList([nn.Linear(2, 1), nn.Linear(1, 1)])

print(len(model.layers))
print([name for name, _ in model.named_parameters()])
