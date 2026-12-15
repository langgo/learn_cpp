import torch

anchors = torch.tensor([0.0, 2.0, 5.0])
outputs = torch.tensor([0.0, 10.0, 16.0])
queries = torch.tensor([-1.0, 0.0, 2.0, 4.0, 5.0, 6.0])
limited = queries.clamp(anchors[0], anchors[-1])
insertion = torch.searchsorted(anchors, limited, right=True)
right = insertion.clamp(1, anchors.numel() - 1)
left = right - 1

relative = (limited - anchors[left]) / (anchors[right] - anchors[left])
result = outputs[left] + relative * (outputs[right] - outputs[left])
print("原始插入位置", insertion.tolist())
print("右锚点索引", right.tolist())
print("插值", result.tolist())
