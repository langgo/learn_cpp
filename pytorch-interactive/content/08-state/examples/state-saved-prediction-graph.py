import io

import torch
from torch import nn

model = nn.Linear(1, 1, bias=False)
with torch.no_grad():
    model.weight.fill_(2)
sample = torch.tensor([[3.]])
stream = io.BytesIO()
torch.save({"model": model.state_dict(), "x": sample, "score": model(sample)}, stream)
stream.seek(0)
archive = torch.load(stream, weights_only=True)

restored = nn.Linear(1, 1, bias=False)
restored.load_state_dict(archive["model"])
old_score = archive["score"]
print("归档预测", old_score.requires_grad, old_score.is_leaf, old_score.grad_fn)
fresh = True
score = restored(archive["x"]) if fresh else old_score
loss = (score - 1).square().sum()
loss.backward()
print("损失", loss.item())
print("模型梯度", restored.weight.grad, "归档预测梯度", old_score.grad)
