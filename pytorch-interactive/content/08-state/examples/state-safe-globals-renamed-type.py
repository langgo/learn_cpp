import io
import pickle
import torch

class LegacyCalibration:
    def __init__(self, gain):
        self.gain = gain

class Calibration:
    pass

legacy_name = f"{LegacyCalibration.__module__}.{LegacyCalibration.__qualname__}"
blob = io.BytesIO()
torch.save({"calibration": LegacyCalibration(3)}, blob)
del LegacyCalibration

def load():
    blob.seek(0)
    return torch.load(blob, weights_only=True)["calibration"]

before = torch.serialization.get_safe_globals()
with torch.serialization.safe_globals([Calibration]):
    try:
        load()
    except pickle.UnpicklingError as error:
        assert legacy_name in str(error)
        print("new_name_only", type(error).__name__)
    else:
        raise AssertionError("the old name was not registered")

mapped = True
if mapped:
    with torch.serialization.safe_globals([(Calibration, legacy_name)]):
        result = load()
        print("映射结果", type(result).__name__, result.gain)
print("许可已恢复", torch.serialization.get_safe_globals() == before)
