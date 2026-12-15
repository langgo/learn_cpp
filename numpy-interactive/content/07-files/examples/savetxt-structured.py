import numpy as np

from io import StringIO

samples = np.array([(9007199254740993, 1.125), (9007199254740994, 2.625)],
                   dtype=[("sample_id", "i8"), ("voltage_v", "f8")])
source = samples
text = StringIO()
np.savetxt(text, source, delimiter=",", fmt=("%d", "%.3f"),
           header="sample_id,voltage_v", comments="")
print(text.getvalue(), end="")
text.seek(0)
restored = np.loadtxt(text, delimiter=",", skiprows=1, dtype=samples.dtype)
print(restored["sample_id"].tolist())
