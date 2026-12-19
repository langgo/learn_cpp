use std::collections::LinkedList;

fn main() {
    let mut left = LinkedList::new();
    for value in [1, 2, 3] {
        left.push_back(value);
    }
    let mut right = left.split_off(1);
    println!("left={left:?}, right={right:?}");
    left.append(&mut right);
    println!("joined={left:?}, right_len={}", right.len());
}
