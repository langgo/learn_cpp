from io import BytesIO

import torch
from torch import nn

training = nn.Linear(1,1,bias=False).eval()
with torch.no_grad():
    training.weight.fill_(2.)
probe = torch.tensor([[3.]])
program = torch.export.export(training,(probe,))
in_memory = program.module()
file = BytesIO()
torch.export.save(program,file)
publish_from_file = True
if publish_from_file:
    file.seek(0)
    deployed = torch.export.load(file).module()
else:
    deployed = in_memory

print("更新前", training(probe).item(),in_memory(probe).item(),deployed(probe).item())
optimizer = torch.optim.SGD(training.parameters(),lr=1.)
training(torch.ones(1,1)).sum().backward()
optimizer.step()
print("更新后", training(probe).item(),in_memory(probe).item(),deployed(probe).item())
