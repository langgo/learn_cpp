from torch.utils.data import ConcatDataset

first = [10, 11]
second = [20, 21]
combined = ConcatDataset([first, second])
print("原边界", combined.cumulative_sizes)
first.append(12)
print("变更后", len(combined), combined[2])

refreshed = ConcatDataset([first, second])
print("重建后", len(refreshed), refreshed[2], list(refreshed))
