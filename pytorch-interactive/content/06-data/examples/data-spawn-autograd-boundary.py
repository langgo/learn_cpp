import torch
from torch.utils.data import DataLoader


def read_rows(rows):
    return rows


def main():
    raw = [1., 2.]
    gain = torch.nn.Parameter(torch.tensor(2.))
    calculate_in_main = True
    dataset = raw if calculate_in_main else gain * torch.tensor(raw)
    loader = DataLoader(dataset, batch_size=2, num_workers=1,
                        multiprocessing_context="spawn", collate_fn=read_rows)
    rows = next(iter(loader))
    predicted = gain * torch.tensor(rows)
    predicted.square().mean().backward()
    print("预测", predicted.tolist(), "增益梯度", gain.grad.item())


if __name__ == "__main__":
    main()
