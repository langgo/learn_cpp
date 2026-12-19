use std::sync::atomic::{AtomicU8, Ordering};

fn main() {
    let flag = AtomicU8::new(0b1100);
    let old = flag.fetch_nand(0b1010, Ordering::SeqCst);
    println!("nand_old={} new={:08b}", old, flag.load(Ordering::SeqCst));
    let mask = AtomicU8::new(0b1100);
    let old = mask.fetch_and(0b1010, Ordering::SeqCst);
    println!("and_old={} new={:08b}", old, mask.load(Ordering::SeqCst));
    let or = AtomicU8::new(0b1100);
    let old = or.fetch_or(0b1010, Ordering::SeqCst);
    println!("or_old={} new={:08b}", old, or.load(Ordering::SeqCst));
}
