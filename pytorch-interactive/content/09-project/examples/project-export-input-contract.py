from io import BytesIO
import json

import torch
from torch import nn


class Scorer(nn.Module):
    def forward(self, values):
        return 2 * values[:, 0] + values[:, 1]


declared_features = ["pressure", "flow"]
required_features = ["pressure", "flow"]
example = torch.tensor([[2., 4.]])
program = torch.export.export(Scorer(), (example,))
include_contract = True
extra = {"schema.json": json.dumps({"features": declared_features})} if include_contract else {}

file = BytesIO()
torch.export.save(program, file, extra_files=extra)
file.seek(0)
loaded_extra = {"schema.json": ""}
restored = torch.export.load(file, extra_files=loaded_extra).module()
score = restored(example)
# 程序可执行与列顺序正确是两项独立条件。
schema = json.loads(loaded_extra["schema.json"]) if loaded_extra["schema.json"] else {}
print("评分", score.tolist())
print("核对列顺序", schema.get("features") == required_features)
