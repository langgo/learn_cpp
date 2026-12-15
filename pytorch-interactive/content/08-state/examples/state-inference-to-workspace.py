import torch

with torch.inference_mode():
    sources = (torch.tensor([1., 2.], dtype=torch.float32),
               torch.tensor([1., 2.], dtype=torch.float64))

force_copy = True
for source in sources:
    work = source.to(torch.float32, copy=force_copy)
    print("源类型、同对象、推理张量", source.dtype, work is source,
          torch.is_inference(work))
    if not torch.is_inference(work):
        work.add_(1)
        print("工作值", work.tolist(), "源值", source.tolist())
