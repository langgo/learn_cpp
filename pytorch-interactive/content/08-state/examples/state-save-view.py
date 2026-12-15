import io
import torch

base = torch.arange(8, dtype=torch.float32)
part = base[2:4]
archive = io.BytesIO()
torch.save(part.clone(), archive)
archive.seek(0)
restored = torch.load(archive, weights_only=True)
print(restored.tolist(), restored.numel())
print(part.untyped_storage().nbytes(), restored.untyped_storage().nbytes())
