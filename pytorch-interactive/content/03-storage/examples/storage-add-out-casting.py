import torch

batches = (torch.tensor([1, -3], dtype=torch.int32),
           torch.tensor([5, 1], dtype=torch.int32))
correction = torch.tensor([0.5, -0.5])
float_output = True
buffer = torch.empty(2, dtype=torch.float32 if float_output else torch.int32)
address = buffer.data_ptr()

for readings in batches:
    try:
        torch.add(readings, correction, out=buffer)
    except RuntimeError as error:
        if float_output:
            raise
        print("预分配目标被拒绝", type(error).__name__)
        buffer.copy_(readings + correction)
    print("工作区", buffer.dtype, buffer.tolist(), buffer.data_ptr() == address)
print("来源", [row.tolist() for row in batches])
