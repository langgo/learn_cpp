import io

import torch
from torch import nn

x = torch.tensor([[1., 0.], [0., 2.]], dtype=torch.float64)
y = torch.tensor([[1.], [2.]], dtype=torch.float64)


def make_objects():
    model = nn.Linear(2, 1, bias=False, dtype=torch.float64)
    with torch.no_grad():
        model.weight.zero_()
    return model, torch.optim.LBFGS(model.parameters(), lr=.5, max_iter=1)


def step(model, optimizer):
    def closure():
        optimizer.zero_grad()
        loss = (model(x) - y).square().mean()
        loss.backward()
        return loss

    optimizer.step(closure)
    with torch.no_grad():
        return [round(v, 6) for v in model.weight.flatten().tolist()]


source, source_optimizer = make_objects()
for _ in range(2):
    step(source, source_optimizer)

artifact = io.BytesIO()
torch.save({"model": source.state_dict(), "optim": source_optimizer.state_dict()}, artifact)
artifact.seek(0)
state = torch.load(artifact, weights_only=True, map_location="cpu")
restored, restored_optimizer = make_objects()
restored.load_state_dict(state["model"])
restore_history = True
if restore_history:
    restored_optimizer.load_state_dict(state["optim"])
print("原对象的下一步", step(source, source_optimizer))
print("恢复对象的下一步", step(restored, restored_optimizer))
