import torch

systems = torch.tensor([[[1., 0.], [0., 1.], [0., 0.]],
                        [[1., 0.], [1., 0.], [0., 0.]],
                        [[1., 0.], [0., 1.], [0., 0.]]], dtype=torch.float64)
observed = torch.tensor([[2., 3., 4.], [2., 2., 0.], [2., 3., 5.]], dtype=torch.float64)
include_rank_deficient = True
if not include_rank_deficient:
    systems[1].copy_(systems[0])

# 让能够处理秩亏的 CPU 驱动返回最小范数解及秩。
result = torch.linalg.lstsq(systems, observed.unsqueeze(-1), driver="gelsd")
prediction = (systems @ result.solution).squeeze(-1)
sse = (prediction - observed).square().sum(dim=1)
deploy = (result.rank == systems.shape[-1]) & (sse <= 16.)
print("解", [[round(x, 6) for x in row] for row in result.solution.squeeze(-1).tolist()])
print("秩与残差字段形状", result.rank.tolist(), tuple(result.residuals.shape))
print("实际残差与放行", [round(x, 6) for x in sse.tolist()], deploy.tolist())
