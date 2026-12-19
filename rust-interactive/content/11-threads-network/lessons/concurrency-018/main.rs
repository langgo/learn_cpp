use std::{sync::mpsc, thread};
fn main() {
    let (tx, rx) = mpsc::sync_channel(0);
    let (permit, wait) = mpsc::channel();
    let handle = thread::spawn(move || {
        let value = rx.recv().unwrap();
        wait.recv().unwrap();
        value * 2
    });
    tx.send(4).unwrap();
    println!("发送成功");
    permit.send(()).unwrap();
    println!("处理结果 {}", handle.join().unwrap());
}
