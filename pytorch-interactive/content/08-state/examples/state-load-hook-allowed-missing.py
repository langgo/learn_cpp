import torch
from torch import nn

model = nn.Module()
model.register_buffer("legacy_threshold", torch.tensor(.5))
model.register_buffer("required_threshold", torch.tensor(1.5))
accept_old = True


def allow_legacy_missing(module, incompatible):
    # 只移除已由迁移协议明确允许的缺失键。
    if "legacy_threshold" in incompatible.missing_keys:
        incompatible.missing_keys.remove("legacy_threshold")


if accept_old:
    model.register_load_state_dict_post_hook(allow_legacy_missing)
try:
    model.load_state_dict({"required_threshold": torch.tensor(4.)}, strict=True)
except RuntimeError as error:
    print("旧档缺键", "legacy_threshold" in str(error))
else:
    print("当前阈值", model.legacy_threshold.item(), model.required_threshold.item())
    # 其余缺键与多键仍交给严格检查。
    try:
        model.load_state_dict({"obsolete": torch.tensor(7.)}, strict=True)
    except RuntimeError as error:
        detail = str(error)
        print("报告中的键", [key in detail for key in ("legacy_threshold", "required_threshold", "obsolete")])
