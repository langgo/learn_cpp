import torch

panel = torch.tensor([[1, 2, 3], [4, 5, 6]])
handle = panel
observer = panel[:, :]
# 已绑定的 handle 仍指向 panel，observer 自己持有形状和步长。
in_place = True
editing = panel.transpose_(0, 1) if in_place else panel.transpose(0, 1)
editing[1, 0] = 9
print("编辑、句柄、旧窗口形状", tuple(editing.shape), tuple(handle.shape), tuple(observer.shape))
print("句柄", handle.tolist())
print("旧窗口", observer.tolist())
