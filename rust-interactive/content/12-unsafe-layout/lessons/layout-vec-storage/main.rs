fn main() {
    let empty: Vec<u16> = Vec::with_capacity(0);
    let mut zero_sized: Vec<()> = Vec::with_capacity(1);
    zero_sized.push(());
    assert_eq!(empty.capacity(), 0);
    assert_eq!(zero_sized.capacity(), usize::MAX);
    println!("empty_capacity={} zst_max={} zst_len={}", empty.capacity(), zero_sized.capacity() == usize::MAX, zero_sized.len());
}
