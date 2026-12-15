import torch

threshold = 0.5
strict = True


def review(prediction, target):
    # 提前拒绝无法计算有效 MAE 的批次。
    if strict:
        if prediction.numel() == 0:
            return "无样本"
        if not prediction.isfinite().all().item():
            return "预测不全有限"
        if prediction.shape != target.shape:
            return "预测与真值形状不匹配"
    mae = (prediction - target).abs().mean()
    return ("拒绝" if (mae > threshold).item() else "通过", mae.item())


target = torch.tensor([0., 2.])
cases = [
    ("空批", target[:0], target[:0]),
    ("坏批", torch.tensor([0.5, torch.nan]), target),
    ("达标", torch.tensor([0.5, 1.5]), target),
    ("超标", torch.tensor([0.5, 1.0]), target),
]
for label, prediction, truth in cases:
    print(label, review(prediction, truth))
