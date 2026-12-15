import torch

matrices = torch.tensor([[[2., 0.], [0., 4.]],
                         [[0., 1.], [0., 0.]],
                         [[1., 1.], [0., 1.]]])
steps = [-1, 0, 2]
invert_all = False
try:
    if invert_all:
        output = torch.linalg.matrix_power(matrices, -1)
    else:
        output = torch.stack([torch.linalg.matrix_power(matrix, n)
                              for matrix, n in zip(matrices, steps)])
except torch.linalg.LinAlgError as error:
    if not invert_all or "singular" not in str(error):
        raise
    print("统一求逆被拒绝", type(error).__name__)
else:
    print("形状", tuple(output.shape))
    for n, result in zip(steps, output):
        print("步数", n, result.tolist())
