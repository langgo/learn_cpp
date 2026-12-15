import torch
from torch.library import Library, opcheck, register_fake

definitions = Library("lesson_offset", "DEF")
definitions.define("score(Tensor readings, float offset) -> Tensor")
correct_fake_dtype = True


def score_cpu(readings, offset):
    return readings + offset


def score_fake(readings, offset):
    return torch.empty_like(readings, dtype=readings.dtype if correct_fake_dtype else torch.float32)


definitions.impl("score", score_cpu, "CPU")
register_fake("lesson_offset::score", score_fake)
operator = torch.ops.lesson_offset.score.default
readings = torch.arange(6., dtype=torch.float64).reshape(2, 3).T
output = operator(readings, 0.)
checks = opcheck(operator, (readings, 0.), test_utils=("test_schema", "test_faketensor"),
                 raise_exception=False)
print("数值", torch.equal(output, readings))
print("注册合同", checks["test_schema"] == "SUCCESS", checks["test_faketensor"] == "SUCCESS")
