import io
from dataclasses import dataclass
import torch
from torch import nn

@dataclass
class LocalRequest:
    reading: torch.Tensor
    gain: torch.Tensor

@dataclass
class Request:
    reading: torch.Tensor
    gain: torch.Tensor

class Calibrate(nn.Module):
    def forward(self, request):
        return request.reading * request.gain

def export(cls):
    request = cls(torch.tensor([2.0, 3.0]), torch.tensor([4.0, 5.0]))
    return request, torch.export.export(Calibrate(), (request,))

local_only = False
if local_only:
    torch.export.register_dataclass(LocalRequest)
else:
    torch.export.register_dataclass(LocalRequest, serialized_type_name="tutorial.local_request.v1")
request, ephemeral = export(LocalRequest)
assert ephemeral.module()(request).tolist() == [8.0, 15.0]
print("local_export_scores", ephemeral.module()(request).tolist())
try:
    torch.export.save(ephemeral, io.BytesIO())
except (NotImplementedError, ValueError) as error:
    print("local_save", type(error).__name__)
else:
    print("输入类型树已保存")

torch.export.register_dataclass(Request,
                                serialized_type_name="learncpp.CalibrationRequest.v1")
request, program = export(Request)
stream = io.BytesIO()
torch.export.save(program, stream)
stream.seek(0)
with torch.serialization.safe_globals([Request]):
    restored = torch.export.load(stream)
new_request = Request(torch.tensor([1.0, 5.0]), torch.tensor([-1.0, 4.0]))
scores = restored.module()(new_request)
assert scores.tolist() == [-1.0, 20.0]
print("round_trip_scores", scores.tolist())
