use std::{sync::mpsc, thread};
fn main() {
    let (tx, rx) = mpsc::channel();
    let handle = thread::spawn(move || {
        let text = String::from("消息");
        tx.send(text).unwrap();
    });
    println!("收到 {}", rx.recv().unwrap());
    handle.join().unwrap();

}
