import torch

scores = torch.tensor([[0., 1.5], [-1., -3.], [4.5, 2.]])
cutoffs = torch.tensor([0., -1.5, 5.])
compact = False


def output_for_row(row, cutoff):
    mask = row >= cutoff
    if compact:
        return row[mask]
    return torch.where(mask, row, 0.), mask, mask.sum()


values, valid, counts = torch.vmap(output_for_row)(scores, cutoffs)
print("原槽位", values.tolist())
print("有效位", valid.tolist())
print("有效数", counts.tolist())
