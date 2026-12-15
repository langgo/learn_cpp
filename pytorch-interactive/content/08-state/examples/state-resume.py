from io import BytesIO

import torch
from torch import nn


def build():
    model = nn.Linear(1, 1, bias=False)
    optimizer = torch.optim.SGD(model.parameters(), lr=0.25, momentum=0.9)
    scheduler = torch.optim.lr_scheduler.StepLR(optimizer, step_size=1, gamma=0.5)
    return model, optimizer, scheduler


def train_epoch(model, optimizer, scheduler):
    sample = torch.rand(1, 1)
    optimizer.zero_grad()
    loss = (model(sample) - 1).square().mean()
    loss.backward()
    optimizer.step()
    scheduler.step()
    return sample


torch.manual_seed(7)
model, optimizer, scheduler = build()
train_epoch(model, optimizer, scheduler)

archive = BytesIO()
torch.save({
    "model": model.state_dict(),
    "optimizer": optimizer.state_dict(),
    "scheduler": scheduler.state_dict(),
    "rng": torch.get_rng_state(),
    "epoch": 1,
}, archive)
reference_sample = train_epoch(model, optimizer, scheduler)

archive.seek(0)
checkpoint = torch.load(archive, map_location="cpu", weights_only=True)
resumed_model, resumed_optimizer, resumed_scheduler = build()
resumed_model.load_state_dict(checkpoint["model"])
resumed_scheduler.load_state_dict(checkpoint["scheduler"])
resumed_optimizer.load_state_dict(checkpoint["optimizer"])
torch.set_rng_state(checkpoint["rng"])

print("开始轮次:", checkpoint["epoch"] + 1)
print("恢复的学习率:", resumed_optimizer.param_groups[0]["lr"])
resumed_sample = train_epoch(resumed_model, resumed_optimizer, resumed_scheduler)
print("抽到相同的样本:", torch.equal(reference_sample, resumed_sample))
print("得到相同的权重:", torch.equal(model.weight, resumed_model.weight))
