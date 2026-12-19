use std::{sync::mpsc, thread};
fn main() {
    let (tx, rx) = mpsc::channel();
    let send_message = true;
    let handle = thread::spawn(move || {
        if send_message { tx.send(7).unwrap(); }
    });
    for _ in 0..2 {
        match rx.recv() {
            Ok(value) => println!("消息 {value}"),
            Err(_) => println!("已断开"),
        }
    }
    handle.join().unwrap();
}
