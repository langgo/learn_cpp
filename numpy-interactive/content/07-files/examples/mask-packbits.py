import numpy as np

flags = np.array([[False, True, True], [True, False, True]])
bitorder = "big"
packed = np.packbits(flags, axis=1, bitorder=bitorder)
restored = np.unpackbits(packed, axis=1, count=flags.shape[1],
                         bitorder=bitorder)
print(flags.nbytes, flags.astype(np.int64).nbytes, packed.nbytes)
print(packed.tolist())
print(restored.tolist())
