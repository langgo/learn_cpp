fn main() {
    let mut values = Vec::with_capacity(8);
    values.push(7_u16);
    values.push(8);
    let additional = 6;
    let before = values.capacity();
    values.reserve(additional);
    let goal = values.len() + additional;
    println!("len={} goal={goal} enough={}", values.len(), values.capacity() >= goal);
    println!("capacity_changed={}", values.capacity() != before);
    let mut oversized = Vec::<u16>::new();
    let error = oversized.try_reserve(usize::MAX).is_err();
    assert!(error);
    println!("oversized_error={error}");
}
