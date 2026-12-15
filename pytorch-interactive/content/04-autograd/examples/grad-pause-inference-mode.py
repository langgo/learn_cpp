import torch

x = torch.tensor(3., requires_grad=True)
leave_inference = True
with torch.inference_mode():
    with torch.inference_mode(not leave_inference), torch.enable_grad():
        score = x.square()
        print("梯度开关、推理模式", torch.is_grad_enabled(), torch.is_inference_mode_enabled())
        print("分数有梯度记录", score.requires_grad)
        if score.requires_grad:
            print("灵敏度", torch.autograd.grad(score, x)[0].item())
    print("回到外层推理", torch.is_inference_mode_enabled())

print("原梯度槽", x.grad)
