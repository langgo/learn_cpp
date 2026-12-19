trait Source {
    fn values(&self) -> impl Iterator<Item = u32>;
}

struct SliceSource(Vec<u32>);
struct RangeSource(u32);

impl Source for SliceSource {
    fn values(&self) -> impl Iterator<Item = u32> {
        self.0.iter().copied()
    }
}

impl Source for RangeSource {
    fn values(&self) -> impl Iterator<Item = u32> {
        0..self.0
    }
}

fn total(source: &impl Source) -> u32 {
    source.values().sum()
}

fn main() {
    let slice = SliceSource(vec![2, 4]);
    let range = RangeSource(5);
    println!("slice={} range={}", total(&slice), total(&range));
}
