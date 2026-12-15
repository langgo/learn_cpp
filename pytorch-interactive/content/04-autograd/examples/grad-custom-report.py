import torch


class Scale(torch.autograd.Function):
    @staticmethod
    def forward(ctx, x):
        score = 3 * x
        report = score.mean()
        # 报表保留数值，反传只使用评分位置的传入梯度。
        ctx.mark_non_differentiable(report)
        return score, report

    @staticmethod
    def backward(ctx, grad_score, grad_report):
        print("上游梯度", grad_score.tolist(), grad_report.item())
        return 3 * grad_score


x = torch.tensor([2., 4.], requires_grad=True)
score, report = Scale.apply(x)
include_report = True
loss = score.sum() + report if include_report else score.sum()
print("评分", score.tolist(), "报表", report.item(), report.requires_grad)
print("损失", loss.item())
loss.backward()
print("输入梯度", x.grad.tolist())
