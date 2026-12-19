use std::cmp::Reverse;
use std::collections::BinaryHeap;

fn main() {
    let mut heap = BinaryHeap::new();
    for value in [3, 1, 5] {
        heap.push(Reverse(value));
    }
    while let Some(Reverse(value)) = heap.pop() {
        println!("next={value}");
    }
}
