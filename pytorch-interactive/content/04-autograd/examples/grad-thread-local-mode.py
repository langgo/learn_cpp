from concurrent.futures import ThreadPoolExecutor

import torch

def square(x):
    return x * x

@torch.no_grad()
def predict(x):
    return square(x)

x = torch.tensor(3., requires_grad=True)
with ThreadPoolExecutor(max_workers=1) as pool:
    with torch.no_grad():
        y = pool.submit(predict, x).result()

print("工作线程的值和梯度标志", y.item(), y.requires_grad)
print("调用线程块外仍可建图", square(x).requires_grad)
