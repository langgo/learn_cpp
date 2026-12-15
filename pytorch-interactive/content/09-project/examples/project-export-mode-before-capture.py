import io

import torch
from torch import nn

source = nn.BatchNorm1d(1, affine=False, eps=.25)
source.running_mean.fill_(1.)
source.running_var.fill_(3.75)
x = torch.tensor([[-2.], [2.]])
capture_eval = True
if capture_eval:
    source.eval()
program = torch.export.export(source, (x,))
stream = io.BytesIO()
torch.export.save(program, stream)
stream.seek(0)
run = torch.export.load(stream).module()

try:
    run.eval()
except NotImplementedError as error:
    print("部署切模式", type(error).__name__)
print("回放评分", [round(v, 6) for v in run(x).flatten().tolist()])
