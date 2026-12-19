use std::thread;
fn main() {
    let text = String::from("Rust");
    let payload = text;
    let handle = thread::spawn(move || payload.len());
    println!("字节 {}", handle.join().unwrap());
}
