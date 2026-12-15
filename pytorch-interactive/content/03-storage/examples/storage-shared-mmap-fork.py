import mmap
import multiprocessing as mp

import torch


def write_middle(local, shared):
    local[1] = 9
    shared[1] = 9
    print("子进程", local.tolist(), shared.tolist(), flush=True)


def main():
    local = torch.tensor([1, 2, 3], dtype=torch.int32)
    context = mp.get_context("fork")
    mapping = mmap.MAP_SHARED
    with mmap.mmap(-1, local.nbytes, flags=mapping,
                   prot=mmap.PROT_READ | mmap.PROT_WRITE) as region:
        shared = torch.frombuffer(region, dtype=torch.int32)
        shared.copy_(local)
        child = context.Process(target=write_middle, args=(local, shared))
        child.start()
        child.join(5)
        if child.is_alive():
            child.terminate()
            child.join()
            raise RuntimeError("子进程没有按时完成")
        if child.exitcode != 0:
            raise RuntimeError("子进程执行失败")
        print("父进程", local.tolist(), shared.tolist())
        del shared


if __name__ == "__main__":
    main()
