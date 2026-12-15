import numpy as np

def run(seed):
    root = np.random.SeedSequence(seed)
    first, second = root.spawn(2)
    later, = root.spawn(1)
    sample = np.random.default_rng(second).integers(1000, size=4)
    return [child.spawn_key for child in (first, second, later)], sample


keys, sample = run(42)
print(keys)
print(np.array_equal(sample, run(42)[1]))
