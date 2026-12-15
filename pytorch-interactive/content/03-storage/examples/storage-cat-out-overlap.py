import torch

cache = torch.tensor([10, 20, 30, 40])
watch = cache[:2]
first, second = cache[:2], cache[2:]
separate_result = True

# 先读出整个拼接结果，再改写读端仍在引用的缓冲区。
if separate_result:
    cache.copy_(torch.cat((second, first)))
else:
    torch.cat((second, first), out=cache)

print("缓冲", cache.tolist())
print("旧切片", watch.tolist())
