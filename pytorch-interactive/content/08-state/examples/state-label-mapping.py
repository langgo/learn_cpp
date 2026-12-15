import io
import torch

archive = io.BytesIO()
torch.save({"model": {"weight": torch.tensor([[0.], [2.]])},
            "labels": ["正常", "复核"]}, archive)
archive.seek(0)
saved = torch.load(archive, weights_only=True, map_location="cpu")
model = torch.nn.Linear(1, 2, bias=False)
model.load_state_dict(saved["model"])
model.eval()
with torch.inference_mode():
    logits = model(torch.ones(1, 1))
    index = logits.argmax(dim=1).item()

label_order = saved["labels"]
print(logits.tolist())
print(index, label_order[index])
