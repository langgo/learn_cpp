import math
import torch

diagonal = torch.tensor([[-2.**50, 2.**50, 2.**50],
                         [2.**-50, 2.**-50, 2.**-50], [1., 0., 2.]])
matrix = torch.diag_embed(diagonal)
stable = True
if stable:
    sign, log_size = torch.linalg.slogdet(matrix)
else:
    det = torch.linalg.det(matrix)
    sign, log_size = det.sign(), det.abs().log()
print("方向", sign.tolist())
print("二进制量级", [round(v, 4) for v in (log_size / math.log(2)).tolist()])
print("判为退化", sign.eq(0).tolist())
