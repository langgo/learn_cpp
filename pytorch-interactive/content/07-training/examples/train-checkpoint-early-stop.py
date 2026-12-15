import torch
from torch.utils.checkpoint import checkpoint, set_checkpoint_early_stop

def run(early_stop):
    x = torch.tensor(3.0, requires_grad=True)
    audit = []

    def score(value):
        y = value.square()
        audit.append("scored")
        return y

    with set_checkpoint_early_stop(early_stop):
        y = checkpoint(score, x, use_reentrant=False)
    y.backward()
    assert y.item() == 9.0 and x.grad.item() == 6.0
    print("early_stop", early_stop, "output", y.item(),
          "gradient", x.grad.item(), "audit_count", len(audit))

run(True)
