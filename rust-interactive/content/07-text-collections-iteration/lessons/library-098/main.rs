fn main() {
    let mut left = Vec::with_capacity(8);
    left.push(String::from("red"));
    left.push(String::from("green"));
    left.push(String::from("blue"));
    let capacity = left.capacity();
    let right = left.split_off(2);
    println!("left={left:?} right={right:?}");
    println!("same_capacity={}", left.capacity() == capacity);
    let empty = left.split_off(left.len());
    println!("empty={}", empty.is_empty());
}
