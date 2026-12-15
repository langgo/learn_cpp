from pathlib import Path
from tempfile import TemporaryDirectory

import torch
from torch import nn
from torch.utils.data import DataLoader, TensorDataset


def make_targets(features):
    return 2 * features[:, :1] - features[:, 1:] + 1


def train_model():
    train_x = torch.tensor([
        [1.0, 1.0], [1.0, -1.0], [-1.0, 1.0], [-1.0, -1.0],
        [2.0, 0.0], [-2.0, 0.0], [0.0, 2.0], [0.0, -2.0],
    ])
    loader = DataLoader(TensorDataset(train_x, make_targets(train_x)), batch_size=4)

    torch.manual_seed(7)
    model = nn.Linear(2, 1)
    loss_fn = nn.MSELoss()
    optimizer = torch.optim.SGD(model.parameters(), lr=0.1)

    model.train()
    for _ in range(30):
        for xb, yb in loader:
            optimizer.zero_grad()
            loss = loss_fn(model(xb), yb)
            loss.backward()
            optimizer.step()

    valid_x = torch.tensor([[2.0, 1.0], [-1.0, -2.0], [0.0, 0.0]])
    model.eval()
    with torch.no_grad():
        torch.testing.assert_close(model(valid_x), make_targets(valid_x), rtol=0, atol=1e-3)
    return model


def save_and_predict(model, path, queries):
    torch.save(model.state_dict(), path)
    restored = nn.Linear(2, 1)
    state = torch.load(path, map_location="cpu", weights_only=True)
    restored.load_state_dict(state)

    restored.eval()
    with torch.inference_mode():
        return restored(queries)


size = int(input())
rows = [list(map(int, input().split())) for _ in range(size)]
queries = torch.tensor(rows, dtype=torch.float32)
model = train_model()
with TemporaryDirectory() as directory:
    path = Path(directory) / "weights.pt"
    queries = queries + torch.tensor([0.0, 0.0])
    forward_calls = []

    def observe_forward(layer, _inputs):
        # 记录新模型前向时的状态，供结课练习核对。
        if isinstance(layer, nn.Linear):
            forward_calls.append(
                (layer is not model, layer.training, torch.is_inference_mode_enabled())
            )

    with nn.modules.module.register_module_forward_pre_hook(observe_forward):
        predictions = save_and_predict(model, path, queries)

    assert path.is_file(), "没有在 path 写入权重文件"
    saved = torch.load(path, map_location="cpu", weights_only=True)
    torch.testing.assert_close(saved, model.state_dict())
    assert (True, False, True) in forward_calls, "请用新模型在评估和推理模式下前向"
    with torch.no_grad():
        torch.testing.assert_close(predictions, model(queries), rtol=0, atol=1e-5)

print(*[round(value) for value in predictions.flatten().tolist()])
