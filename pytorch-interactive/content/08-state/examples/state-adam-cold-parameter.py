from io import BytesIO
import torch
from torch import nn

def build():
    weights = nn.ModuleList([nn.Linear(1, 1, bias=False) for _ in range(2)])
    with torch.no_grad():
        for head in weights:
            head.weight.zero_()
    optimizer = torch.optim.Adam(weights.parameters(), lr=0.1)
    return weights, optimizer

def train(weights, optimizer, include_second):
    optimizer.zero_grad()
    loss = (weights[0].weight - 2).square().sum()
    if include_second:
        loss = loss + (weights[1].weight + 1).square().sum()
    loss.backward()
    optimizer.step()

original, adam = build()
train(original, adam, False)
saved = {"weights": original.state_dict(), "optimizer": adam.state_dict()}
print("组大小和历史数", len(saved["optimizer"]["param_groups"][0]["params"]),
      len(saved["optimizer"]["state"]))

stream = BytesIO()
torch.save(saved, stream)
stream.seek(0)
saved = torch.load(stream, weights_only=True)
restored, next_adam = build()
restored.load_state_dict(saved["weights"])
next_adam.load_state_dict(saved["optimizer"])

train(original, adam, True)
train(restored, next_adam, True)
print("续训步数", [int(next_adam.state[p]["step"].item()) for p in restored.parameters()])
print("与连续训练一致", all(torch.equal(a, b) for a, b in zip(original.parameters(), restored.parameters())))
