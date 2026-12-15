import numpy as np

from io import BytesIO

labels = np.array(["north", "south"], dtype=object)
packet = BytesIO()
np.savez(packet, count=np.array([3, 8]), label=labels)
packet.seek(0)

with np.load(packet, allow_pickle=False) as archive:
    print(archive.files)
    print(archive["count"].tolist())
    try:
        print(archive["label"].tolist())
    except ValueError:
        print("ValueError")
