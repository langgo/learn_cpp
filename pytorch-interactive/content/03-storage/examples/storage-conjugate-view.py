import torch

signal = torch.tensor([1 + 2j, 3 + 4j], dtype=torch.complex64)
live = signal.conj()
record = live.resolve_conj()
print("待共轭标志", live.is_conj(), record.is_conj())
print("与源共享起点", live.data_ptr() == signal.data_ptr(), record.data_ptr() == signal.data_ptr())

signal[0] = 5 + 6j
print("源", signal.tolist())
print("面板读数", live.tolist())
print("诊断快照", record.tolist())
