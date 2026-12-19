fn main() {
    let requested = 16;
    let mut values = Vec::with_capacity(requested);
    values.extend([10_u16, 20, 30]);
    println!("requested={requested} len={} enough={}", values.len(), values.capacity() >= requested);
    let boxed = values.into_boxed_slice();
    println!("boxed_len={} values={boxed:?}", boxed.len());
    let restored = boxed.into_vec();
    println!("restored_len={} capacity={} values={restored:?}", restored.len(), restored.capacity());
}
