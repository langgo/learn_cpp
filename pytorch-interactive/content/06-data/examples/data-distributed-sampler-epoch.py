from torch.utils.data import DistributedSampler

source = range(8)
samplers = [DistributedSampler(source, num_replicas=2, rank=rank,
                               shuffle=True, seed=0) for rank in range(2)]
same_epoch = True
for epoch in (0, 1):
    shards = []
    for rank, sampler in enumerate(samplers):
        selected_epoch = epoch if same_epoch else epoch + rank
        sampler.set_epoch(selected_epoch)
        shards.append(list(sampler))
    print("轮次", epoch, "分片", shards)
    print("全体各出现一次", sorted(shards[0] + shards[1]) == list(source))
