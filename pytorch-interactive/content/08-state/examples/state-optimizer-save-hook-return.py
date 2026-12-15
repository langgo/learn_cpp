from io import BytesIO

import torch


def update(parameter, optimizer):
    optimizer.zero_grad()
    parameter.abs().backward()
    optimizer.step()


def strip_audit_label(optimizer, state):
    clean_groups = [
        {key: value for key, value in group.items() if key != "audit_label"}
        for group in state["param_groups"]
    ]
    return {**state, "param_groups": clean_groups} if clean_archive else None


weight = torch.nn.Parameter(torch.tensor(3.0))
optimizer = torch.optim.SGD(
    [{"params": [weight], "audit_label": "night"}], lr=0.5, momentum=0.5
)
update(weight, optimizer)

clean_archive = True
archive = BytesIO()
with optimizer.register_state_dict_post_hook(strip_audit_label):
    torch.save({"weight": weight.detach(), "optimizer": optimizer.state_dict()}, archive)
archive.seek(0)
checkpoint = torch.load(archive, weights_only=True, map_location="cpu")
saved_optimizer = checkpoint["optimizer"]
saved_group = saved_optimizer["param_groups"][0]
(saved_id,) = saved_group["params"]

print("运行分组名", optimizer.param_groups[0]["audit_label"])
print("档案含展示名", "audit_label" in saved_group)
print("档案动量", saved_optimizer["state"][saved_id]["momentum_buffer"].item())

restored = torch.nn.Parameter(checkpoint["weight"])
restored_optimizer = torch.optim.SGD([restored], lr=0.5, momentum=0.5)
restored_optimizer.load_state_dict(saved_optimizer)
update(restored, restored_optimizer)
update(weight, optimizer)
torch.testing.assert_close(restored, weight)
print("恢复和连续更新", restored.item(), weight.item())
