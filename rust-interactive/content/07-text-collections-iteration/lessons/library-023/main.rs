use std::collections::VecDeque;

fn main() {
    let mut queue = VecDeque::with_capacity(4);
    for value in [1, 2, 3, 4] {
        queue.push_back(value);
    }
    queue.pop_front();
    queue.pop_front();
    queue.push_back(5);
    queue.push_back(6);
    let (first, second) = queue.as_slices();
    println!("parts_len={}, logical={queue:?}", first.len() + second.len());
    let contiguous = queue.make_contiguous();
    println!("contiguous={contiguous:?}");
}
