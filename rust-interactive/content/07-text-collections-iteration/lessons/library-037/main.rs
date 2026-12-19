use std::collections::BinaryHeap;

fn main() {
    let mut heap = BinaryHeap::from([3, 1, 5, 2]);
    let mut membership: Vec<i32> = heap.iter().copied().collect();
    membership.sort();
    println!("members={membership:?}");
    let ascending = heap.clone().into_sorted_vec();
    println!("ascending={ascending:?}");
    while let Some(value) = heap.pop() {
        println!("pop={value}");
    }
}
