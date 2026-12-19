use std::mem::{size_of, align_of};
#[repr(align(8))]
struct AlignedEmpty;
fn main() {
    assert_eq!(size_of::<AlignedEmpty>(), 0);
    assert!(align_of::<AlignedEmpty>() >= 8);
    println!("bytes={} alignment={} array_bytes={}", size_of::<AlignedEmpty>(), align_of::<AlignedEmpty>(), size_of::<[AlignedEmpty; 3]>());
}
