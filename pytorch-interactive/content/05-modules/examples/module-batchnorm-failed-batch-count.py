import torch
from torch import nn

norm = nn.BatchNorm1d(1, momentum=None)
complete = torch.tensor([[2.], [4.]])
preview = torch.tensor([[100.]])
another = torch.tensor([[8.], [10.]])
guard_preview = True

def status():
    return norm.num_batches_tracked.item(), norm.running_mean.item()


norm(complete)
print("首批后", status())
if guard_preview and preview.shape[0] <= 1:
    print("入口拦截预览")
else:
    try:
        norm(preview)
    except ValueError as error:
        if "more than 1 value per channel" not in str(error):
            raise
        print("训练前向拒绝预览")
print("预览后", status())
norm(another)
print("第二批后", status())
