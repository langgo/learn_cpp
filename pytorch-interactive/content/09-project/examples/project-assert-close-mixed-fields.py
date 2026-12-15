import torch

reference = {"score": torch.tensor([.10, .25]), "id": torch.tensor([100, 200])}
candidate = {"score": torch.tensor([.11, .25]), "id": torch.tensor([100, 201])}
compare_fields = True
try:
    if compare_fields:
        assert candidate.keys() == reference.keys()
        torch.testing.assert_close(candidate["score"], reference["score"], rtol=.02, atol=.02)
        torch.testing.assert_close(candidate["id"], reference["id"], rtol=0, atol=0)
    else:
        torch.testing.assert_close(candidate, reference, rtol=.02, atol=.02)
except AssertionError:
    print("验收拒绝")
else:
    print("验收通过")
