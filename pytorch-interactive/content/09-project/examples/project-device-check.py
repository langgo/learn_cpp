import torch

policy = "auto"
cuda_available = torch.cuda.is_available()
mps_available = torch.backends.mps.is_available()

preferred = "cpu"
if policy == "auto":
    if cuda_available:
        preferred = "cuda"
    elif mps_available:
        preferred = "mps"

# 取消下一行注释可查看当前机器的探测结果和候选设备。
# print(cuda_available, mps_available, preferred)
availability = {"cpu": True, "cuda": cuda_available, "mps": mps_available}
print("选择策略", policy)
print("候选设备可用", availability[preferred])

# 本例固定在 CPU 执行，以便在没有加速设备的机器上运行。
features = torch.tensor([[1.0, 2.0]], device="cpu")
weights = torch.tensor([[2.0], [-1.0]], device=features.device)
print("实际执行设备", features.device.type)
print("预测", (features @ weights + 1).item())
