import torch
from torch import nn

events = []
in_flight = set()


class Meter(nn.Module):
    def forward(self, readings, *, meter_id):
        if bool((readings < 0).any()):
            raise ValueError("negative reading")
        return readings.mean() + 1


def validate(module, args, kwargs):
    meter_id = kwargs["meter_id"]
    events.append(("validate", meter_id))
    if meter_id not in (11, 12):
        raise ValueError("unknown meter")


def start(module, args, kwargs):
    meter_id = kwargs["meter_id"]
    in_flight.add(meter_id)
    events.append(("start", meter_id))


def finish(module, args, kwargs, output):
    meter_id = kwargs["meter_id"]
    in_flight.discard(meter_id)
    events.append(("finish", meter_id, "rejected" if output is None else "ok"))


model = Meter()
model.register_forward_pre_hook(validate, with_kwargs=True)
start_before_validation = True
# 追加的 start 排到已有校验前，finish 即使模块调用报错也有机会运行。
model.register_forward_pre_hook(start, prepend=start_before_validation, with_kwargs=True)
model.register_forward_hook(finish, always_call=True, with_kwargs=True)

for meter_id, values in ((11, [2., 6.]), (99, [3., 5.]), (12, [4., -2.])):
    try:
        result = model(torch.tensor(values), meter_id=meter_id).item()
    except ValueError as error:
        result = str(error)
    print(meter_id, result, sorted(in_flight))
print("钩子顺序", events)
