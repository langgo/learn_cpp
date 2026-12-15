from torch.utils.data import DataLoader


def keep_ids(rows):
    return rows


def make_loader():
    return DataLoader(list(range(6)), batch_size=2, num_workers=1,
                      persistent_workers=True, collate_fn=keep_ids)


def main():
    train = make_loader()
    main_iterator = iter(train)
    first = next(main_iterator)
    separate = True
    preview = make_loader() if separate else train
    preview_iterator = iter(preview)
    preview_batches = [next(preview_iterator), next(preview_iterator)]
    print("同一个迭代器", main_iterator is preview_iterator)
    print("预览批次", preview_batches)
    # 释放独立的预览加载器，训练迭代器仍由 train 持有。
    del preview_iterator, preview
    print("训练批次", [first] + list(main_iterator))


if __name__ == "__main__":
    main()
