import torch
from torch import nn

old = {"weight_ih": torch.tensor([[1.], [-1.], [2.], [0.5]]),
       "weight_hh": torch.tensor([[0.], [1.], [-1.], [1.]]),
       "bias_ih": torch.tensor([0., 1., 0., -0.5]),
       "bias_hh": torch.tensor([1., 0., -1., 0.5])}
reorder = True
order = torch.tensor([1, 0, 3, 2])
cell = nn.LSTMCell(1, 1)
cell.load_state_dict({key: value.index_select(0, order) for key, value in old.items()}
                     if reorder else old)
h, c = torch.tensor([[0.25]]), torch.tensor([[-0.5]])
for entry in (1., -1.):
    h, c = cell(torch.tensor([[entry]]), (h, c))
    print("h、c", round(h.item(), 6), round(c.item(), 6))
