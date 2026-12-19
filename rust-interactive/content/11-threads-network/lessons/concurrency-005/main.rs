use std::thread;
fn main() {
    let data = [10, 20, 30];
    let count = thread::scope(|scope| {
        let handle = scope.spawn(|| data.len());
        handle.join().unwrap()
    });
    println!("长度 {count}");

}
