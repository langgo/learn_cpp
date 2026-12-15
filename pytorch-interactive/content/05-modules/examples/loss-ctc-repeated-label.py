import torch
from torch import nn

blank, a, b = 0, 1, 2
frames = 2
log_prob = torch.zeros(frames, 1, 3).log_softmax(dim=-1)
criterion = nn.CTCLoss(blank=blank, reduction="none")

for labels in ([a, b], [a, a]):
    observed = criterion(log_prob, torch.tensor(labels), torch.tensor([frames]),
                         torch.tensor([len(labels)]))
    print("标签", labels, "损失", round(observed.item(), 6),
          "可对齐", bool(observed.isfinite().item()))
