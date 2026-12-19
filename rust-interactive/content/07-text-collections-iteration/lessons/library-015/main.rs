fn main() {
    let mut values: Vec<i32> = Vec::with_capacity(4);
    println!("len={}, enough={}", values.len(), values.capacity() >= 4);
    println!("first={:?}", values.get(0));
    values.push(7);
    println!("len={}, first={:?}", values.len(), values.get(0));

    let capacity = values.capacity();
    values.clear();
    println!("cleared={} retained_capacity={}", values.len(), values.capacity() == capacity);
}
