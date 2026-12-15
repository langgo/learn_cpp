import torch
from torch.nn import functional as F

# 3 个时间步，2 条样本，每步包含空白符和两个标签。
log_probs = torch.zeros(3, 2, 3).log_softmax(dim=-1)
targets = torch.tensor([1, 1, 2])
input_lengths = torch.tensor([3, 3])
target_lengths = torch.tensor([1, 2])

individual = F.ctc_loss(log_probs, targets, input_lengths, target_lengths,
                        reduction="none")
mode = "mean"
loss = F.ctc_loss(log_probs, targets, input_lengths, target_lengths,
                  reduction=mode)
print("逐条损失", [round(x, 4) for x in individual.tolist()])
print("接口结果", round(loss.item(), 4))
print("先逐条除长度再平均", round((individual / target_lengths).mean().item(), 4))
print("总损失除以标签总数", round((individual.sum() / target_lengths.sum()).item(), 4))
