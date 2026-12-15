import torch

raw = torch.tensor([2., 5., 1., 4., 7.])
adjustment = torch.tensor([10., 20., 30., 40., 50.])
offsets = torch.tensor([0, 2, 5])
same_offsets = True
other = offsets if same_offsets else offsets.clone()

left = torch.nested.nested_tensor_from_jagged(raw, offsets=offsets)
right = torch.nested.nested_tensor_from_jagged(adjustment, offsets=other)
print("数值存储共享", left.values().data_ptr() == raw.data_ptr(),
      right.values().data_ptr() == adjustment.data_ptr())
print("偏移内容与身份", torch.equal(offsets, other), offsets is other)

total = left + right
print("布局", total.layout)
print("各记录", [row.tolist() for row in total.unbind()])
