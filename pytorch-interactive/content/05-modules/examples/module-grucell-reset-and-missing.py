import torch
from torch import nn

cell = nn.GRUCell(input_size=1, hidden_size=1, bias=False)
with torch.no_grad():
    cell.weight_hh.zero_()
    cell.weight_ih.zero_()
    cell.weight_ih[2, 0] = 1.

hidden = torch.tensor([[2.], [4.], [8.]])
frames = [torch.tensor([[1.], [float("nan")], [float("nan")]]), torch.tensor([[0.], [1.], [0.]])]
reconnected = [torch.tensor([[True], [False], [True]]), torch.tensor([[False], [True], [False]])]
reset_first = True

with torch.no_grad():
    for readings, reset in zip(frames, reconnected):
        valid = torch.isfinite(readings)
        # 先丢掉重连行的旧状态。缺测并不取消重连动作。
        previous = torch.where(reset, 0., hidden)
        cleaned = torch.where(valid, readings, 0.)
        proposed = cell(cleaned, previous)
        hidden = torch.where(valid, proposed, previous if reset_first else hidden)
        print([f"{value:.4f}" for value in hidden.flatten().tolist()])
