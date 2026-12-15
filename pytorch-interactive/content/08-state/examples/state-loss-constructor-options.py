import io

import torch
from torch import nn

options = {"label_smoothing": .3, "reduction": "none"}
weights = torch.tensor([1., 2., 3.])
old_loss = nn.CrossEntropyLoss(weight=weights, **options)
archive = io.BytesIO()
torch.save({"options": options, "loss": old_loss.state_dict()}, archive)
archive.seek(0)
state = torch.load(archive, weights_only=True, map_location="cpu")

restore_options = True
selected = state["options"] if restore_options else {"reduction": "none"}
new_loss = nn.CrossEntropyLoss(weight=torch.ones_like(weights), **selected)
new_loss.load_state_dict(state["loss"])

logits = torch.tensor([[2., 0., -2.]])
labels = torch.tensor([0])
print("状态字段", list(state["loss"]), "重载权重", new_loss.weight.tolist())
print("旧损失和新损失", [round(fn(logits, labels).item(), 4) for fn in (old_loss, new_loss)])
