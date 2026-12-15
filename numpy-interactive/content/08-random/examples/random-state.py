import numpy as np

rng = np.random.default_rng(42)
initial_state = rng.bit_generator.state
first = rng.integers(2**40, size=3)
second = rng.integers(2**40, size=3)

replay = np.random.default_rng(42)
print("原生成器的状态已改变", rng.bit_generator.state != initial_state)
print("重放从初始状态开始", replay.bit_generator.state == initial_state)
replayed_first = replay.integers(2**40, size=3)
replayed_second = replay.integers(2**40, size=3)
matches = np.array_equal(first, replayed_first) and np.array_equal(second, replayed_second)
print("两批样本均可重现", matches)
