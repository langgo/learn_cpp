import numpy as np

video = np.arange(24).reshape(2, 2, 3, 2)
moved = np.moveaxis(video, -1, 1)
swapped = video.swapaxes(-1, 1)
print(moved.shape, swapped.shape)
print(moved[1, 0].reshape(-1).tolist())
print(video[1, :, :, 0].reshape(-1).tolist())
