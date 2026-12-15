import torch

augment = torch.Generator(device="cpu").manual_seed(17)
debug = torch.Generator(device="cpu").manual_seed(42)
saved = augment.get_state()
first = torch.rand(4, generator=augment)
after = augment.get_state()
torch.rand(20, generator=debug)
print("调试消耗增强状态", not torch.equal(after, augment.get_state()))

augment.set_state(saved)
repeat = torch.rand(4, generator=augment)
print("复现输出", torch.equal(first, repeat))
print("复现结束状态", torch.equal(after, augment.get_state()))
