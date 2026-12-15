import numpy as np

from pathlib import Path
from tempfile import TemporaryDirectory

samples = np.array([[10., 20., 30.], [11., 21., 31.]])
channels = np.array([2, 0, 2])

with TemporaryDirectory() as directory:
    path = Path(directory) / "output.npy"
    output = np.lib.format.open_memmap(
        path, mode="w+", dtype=np.float32,
        shape=(samples.shape[0], channels.size),
    )
    for start in range(samples.shape[0]):
        stop = start + 1
        output[start:stop] = samples[start:stop, channels]
    print(output.dtype.name, output.shape)
    print(output.tolist())
    del output
