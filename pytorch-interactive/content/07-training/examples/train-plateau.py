import torch

weight = torch.tensor(0., requires_grad=True)
optimizer = torch.optim.SGD([weight], lr=0.2)
schedule = torch.optim.lr_scheduler.ReduceLROnPlateau(
    optimizer, mode="min", factor=0.5, patience=1, threshold=0.0
)
validation_losses = [1., 0.8, 0.8, 0.9, 0.7]

for value in validation_losses:
    schedule.step(value)
    print(f"验证 {value:.1f}，下一轮学习率 {optimizer.param_groups[0]['lr']:.2f}")
