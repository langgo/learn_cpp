from concurrent.futures import ThreadPoolExecutor

import torch
from torch import nn


def main():
    layer = nn.Linear(2, 1, bias=False)
    with torch.no_grad():
        layer.weight.copy_(torch.tensor([[1.001, 1.0]]))
    x = torch.tensor([[1.0, -1.0]])

    def score(enable):
        with torch.autocast("cpu", dtype=torch.bfloat16, enabled=enable):
            return layer(x)

    enter_worker_scope = True
    with ThreadPoolExecutor(max_workers=1) as pool:
        # 外层设置只对当前线程生效。
        with torch.autocast("cpu", dtype=torch.bfloat16):
            if enter_worker_scope:
                output = pool.submit(score, True).result()
            else:
                output = pool.submit(layer, x).result()

    returned = output.float()
    print("结果", output.dtype, returned.dtype, round(returned.item(), 6))
    print("参数", layer.weight.dtype)


if __name__ == "__main__":
    main()
