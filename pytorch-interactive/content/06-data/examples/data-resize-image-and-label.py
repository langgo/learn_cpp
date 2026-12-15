import torch
from torch.nn import functional as F
from torch.utils.data import DataLoader, Dataset


class Segments(Dataset):
    def __len__(self):
        return 1

    def __getitem__(self, index):
        image = torch.tensor([[0., 4.], [8., 12.]])[None, None]
        labels = torch.tensor([[0, 4], [255, 4]])[None, None]
        image = F.interpolate(image, size=(4, 4), mode="bilinear", align_corners=False)
        use_nearest = True
        if use_nearest:
            resized = F.interpolate(labels.float(), size=(4, 4), mode="nearest")
        else:
            resized = F.interpolate(labels.float(), size=(4, 4), mode="bilinear",
                                    align_corners=False)
        print("标签位置 1,1 转整数前", resized[0, 0, 1, 1].item())
        return image[0], resized[0, 0].long()


image, labels = next(iter(DataLoader(Segments(), batch_size=1)))
print("图像形状与像素", tuple(image.shape), image[0, 0, 1, 1].item())
print("标签形状、类型和值集", tuple(labels.shape), labels.dtype, labels.unique().tolist())
