use std::num::NonZeroUsize;

fn main() {
    let count: NonZeroUsize = std::thread::available_parallelism().unwrap();
    let raw: usize = count.get();
    println!("raw_gt_zero={} same={}", raw > 0, count.get() == raw);
}
