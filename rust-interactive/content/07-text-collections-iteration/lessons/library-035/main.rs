use std::collections::BinaryHeap;

fn main() {
    let mut heap = BinaryHeap::from([3, 1, 5]);
    println!("peek={:?}, len={}", heap.peek(), heap.len());
    println!("pop={:?}, len={}", heap.pop(), heap.len());
    println!("next={:?}", heap.pop());
    println!("last={:?}, empty={:?}", heap.pop(), heap.pop());
}
