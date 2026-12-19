use std::thread;
fn main() {
    let mut data = [1, 2, 3, 4];
    let (left, right) = data.split_at_mut(2);
    thread::scope(|scope| {
        scope.spawn(move || left[0] += 10);
        scope.spawn(move || right[0] += 20);
    });
    println!("{data:?}");
}
