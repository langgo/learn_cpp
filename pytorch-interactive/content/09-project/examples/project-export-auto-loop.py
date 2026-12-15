import torch
from torch import nn
from torch.export import Dim, export


class BatchTotal(nn.Module):
    def __init__(self, vectorized):
        super().__init__()
        self.vectorized = vectorized

    def forward(self, x):
        if self.vectorized:
            return (2 * x).sum(dim=0)
        total = torch.zeros_like(x[0])
        for index in range(x.shape[0]):
            total = total + 2 * x[index]
        return total


def validate(label, vectorized, batch_dim, sizes):
    program = export(BatchTotal(vectorized), (torch.ones(2, 2),),
                     dynamic_shapes=({0: batch_dim},))
    score = program.module()
    for rows in sizes:
        inputs = torch.arange(1., rows * 2 + 1).reshape(rows, 2)
        try:
            print(label, rows, score(inputs).tolist())
        except AssertionError as error:
            print(label, rows, "产物拒绝", error)


# 只改计算写法，两个产物都让导出器自动推断。
validate("循环 AUTO", False, Dim.AUTO, (2, 3))
validate("归约 AUTO", True, Dim.AUTO, (2, 3))

# 固定归约写法，再只改批长约束。
declare_range = True
batch = Dim("batch", min=1, max=4) if declare_range else Dim.AUTO
validate("范围探针", True, batch, (3, 5))
