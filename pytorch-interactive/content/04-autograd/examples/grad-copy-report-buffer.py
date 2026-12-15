import torch

def run(detach_report, backward_from_report):
    weight = torch.tensor(1., requires_grad=True)
    report = torch.zeros(())
    for factor in (2, 3):
        weight.grad = None
        score = weight.square() * factor
        # 保存数值时可切断报表与当前求导记录的连接。
        report.copy_(score.detach() if detach_report else score)
        loss = report if backward_from_report else score
        loss.backward()
        print(factor, report.item(), report.requires_grad, weight.grad.item())


print("只复制数值")
run(detach_report=True, backward_from_report=False)

print("记录复制操作")
backward_from_report = False
run(detach_report=False, backward_from_report=backward_from_report)
