import torch

coordinates = torch.tensor([[0, 1], [0, 1]], dtype=torch.int64)
scores = torch.tensor([2., 5.], dtype=torch.float32)
incoming = torch.sparse_coo_tensor(coordinates, scores, (2, 2), is_coalesced=True, check_invariants=True)
keep_clone = True
# 对稀疏张量复制坐标和值两部分，一起保留 COO 格式。
previous = incoming.clone() if keep_clone else incoming.coalesce()

# 下一批重用原缓冲，改写后的坐标依然按行排序且不重复。
coordinates[1, 0] = 1
scores[0] = 8.
print("采集表", incoming.to_dense().tolist())
print("上批表", previous.to_dense().tolist())
print("上批布局", previous.layout)
