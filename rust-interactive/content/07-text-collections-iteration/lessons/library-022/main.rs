use std::collections::VecDeque;

fn main() {
    let mut queue = VecDeque::with_capacity(1);
    queue.push_back("first");
    queue.push_back("second");
    println!("queued={}", queue.len());
    println!("removed={:?}", queue.pop_front());
    println!("remaining={queue:?}");
    println!("next={:?}, empty={:?}", queue.pop_front(), queue.pop_front());
}
