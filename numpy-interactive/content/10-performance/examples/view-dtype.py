import numpy as np

# >u2 表示每个无符号整数用两个字节，以高字节在前的顺序保存。
words = np.array([0x0102, 0x0304], dtype=">u2")
octets = words.view(np.uint8)
print(octets.shape, octets.tolist())

octets[1] = 9
print(np.shares_memory(words, octets))
print(words.tolist())
