from io import BytesIO

import torch

calls = []


def tag(storage):
    if storage.device.type == "cpu":
        calls.append("tag")
        return "tutorial-cpu"
    return None


def restore(storage, location):
    if location == "tutorial-cpu":
        calls.append("restore")
        return storage
    return None


# 每次运行都是独立 Python 进程。
torch.serialization.register_package(5, tag, restore)
stream = BytesIO()
torch.save(torch.tensor([4, 7]), stream)
print("保存调用", calls)
calls.clear()

accept_storage = False


def locate(storage, location):
    calls.append(location)
    return storage if accept_storage else None


stream.seek(0)
restored = torch.load(stream, map_location=locate, weights_only=True)
print("读取调用", calls)
print("权重", restored.tolist())
