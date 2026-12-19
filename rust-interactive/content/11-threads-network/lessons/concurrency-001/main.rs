use std::thread;
fn main() {
    let handle = thread::spawn(|| 6 * 7);
    let value = handle.join().unwrap();
    println!("结果 {value}");
}
