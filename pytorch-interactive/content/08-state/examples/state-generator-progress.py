from io import BytesIO
from pickle import UnpicklingError

import torch


def round_trip(value):
    archive = BytesIO()
    torch.save(value, archive)
    archive.seek(0)
    return torch.load(archive, weights_only=True, map_location="cpu")


current = torch.Generator().manual_seed(432)
delivered = torch.randint(0, 1000, (3,), generator=current)
saved_state = round_trip(current.get_state())
try:
    round_trip(current)
except UnpicklingError:
    print("对象档被拒绝")
else:
    print("对象档可读")

restore_progress = True
resume = torch.Generator()
if restore_progress:
    resume.set_state(saved_state)
else:
    resume.manual_seed(current.initial_seed())
next_original = torch.randint(0, 1000, (4,), generator=current)
next_resumed = torch.randint(0, 1000, (4,), generator=resume)
print("已交付条数", delivered.numel())
print("续接一致", torch.equal(next_original, next_resumed))
