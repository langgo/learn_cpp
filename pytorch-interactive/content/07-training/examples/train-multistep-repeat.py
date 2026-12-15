import torch

weight = torch.nn.Parameter(torch.tensor(2.))
optimizer = torch.optim.SGD([weight], lr=.8)
milestones = [2, 2, 3, 4]
keep_repeats = True
# 重复的 2 代表两个同时生效的倍率。
chosen = milestones if keep_repeats else sorted(set(milestones))
schedule = torch.optim.lr_scheduler.MultiStepLR(optimizer, milestones=chosen, gamma=.5)

used = []
prepared = []
for step in range(5):
    optimizer.zero_grad()
    weight.backward()
    used.append(optimizer.param_groups[0]["lr"])
    optimizer.step()
    schedule.step()
    prepared.append(optimizer.param_groups[0]["lr"])
print("本步使用", used)
print("下步准备", prepared)
print(f"参数 {weight.item():.2f}")
