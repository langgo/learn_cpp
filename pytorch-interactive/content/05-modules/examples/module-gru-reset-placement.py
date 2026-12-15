import torch
from torch import nn

gru = nn.GRU(1, 2, batch_first=True, dtype=torch.float64)
h = torch.tensor([1., 2.], dtype=torch.float64)
r = h.new_tensor([0.25, 0.75])
hidden_weights = h.new_tensor([[0., 1.], [1., 0.]])

with torch.no_grad():
    for parameter in gru.parameters():
        parameter.zero_()
    gru.bias_ih_l0[:2].copy_(r.logit())
    gru.weight_hh_l0[4:].copy_(hidden_weights)
    output, _ = gru(h.new_zeros((1, 1, 1)), h.reshape(1, 1, 2))

after_mix = True
gated = r * (hidden_weights @ h) if after_mix else hidden_weights @ (r * h)
reference = 0.5 * gated.tanh() + 0.5 * h
print("模块", [round(v, 6) for v in output.flatten().tolist()])
print("手写", [round(v, 6) for v in reference.tolist()])
print("一致", torch.allclose(output.flatten(), reference))
