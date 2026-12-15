import torch

def prepare(x):
    outputs = x.new_full((x.shape[0], 3), 0)
    return x[:, :4], x[:, 4:], outputs

try_copy = False
for n in (2, 0):
    preview = prepare(torch.empty(n, 6, device="meta"))
    print("规划", [tuple(t.shape) for t in preview], preview[-1].device.type)
    if try_copy and n:
        preview[-1].to("cpu")

    x = torch.empty(n, 6, dtype=torch.float64)
    outputs = prepare(x)[-1]
    print("工作区", outputs.dtype, outputs.tolist())
    outputs[:, 0] = 3
    print("写首列", outputs.tolist())
