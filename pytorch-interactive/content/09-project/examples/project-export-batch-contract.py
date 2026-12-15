from io import BytesIO
import torch
from torch import nn

model = nn.Linear(2, 1).eval()
with torch.no_grad():
    model.weight.copy_(torch.tensor([[2.0, -1.0]]))
    model.bias.fill_(1)

batch = torch.export.Dim("batch", min=1, max=4)
exported = torch.export.export(model, (torch.zeros(2, 2),),
                               dynamic_shapes=({0: batch},))
archive = BytesIO()
torch.export.save(exported, archive)
archive.seek(0)
loaded = torch.export.load(archive).module()

def predict(x):
    if x.ndim != 2 or x.shape[1] != 2 or not 1 <= x.shape[0] <= 4:
        raise ValueError("评分入口要求 1 至 4 条且每条两列")
    return loaded(x)

print("单条", predict(torch.tensor([[3.0, 5.0]])).flatten().tolist())
print("四条", predict(torch.tensor([[0.0, 0.0], [1.0, 0.0],
                                  [0.0, 1.0], [1.0, 1.0]])).flatten().tolist())

for shape in ((5, 2), (2, 3)):
    try:
        loaded(torch.zeros(shape))
    except AssertionError:
        print("导出物拒绝", shape)

sample = torch.zeros(0, 2)
print("导出物直接执行空批", tuple(loaded(sample).shape))
check = predict
entry_name = "服务入口" if check is predict else "导出模块"
try:
    output = check(sample)
except ValueError:
    print(entry_name + "拒绝空批")
else:
    print(entry_name + "接受空批", tuple(output.shape))
