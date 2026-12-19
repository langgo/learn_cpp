use std::{sync::mpsc::{self, RecvTimeoutError}, time::Duration};
fn main() {
    let (tx, rx) = mpsc::channel();
    let close = false;
    let sender = if close { drop(tx); None } else { Some(tx) };
    match rx.recv_timeout(Duration::from_millis(1)) {
        Err(RecvTimeoutError::Timeout) => println!("等待到期"),
        Err(RecvTimeoutError::Disconnected) => println!("已断开"),
        Ok(value) => println!("消息 {value}"),
    }
    if let Some(tx) = sender {
        tx.send(8).unwrap();
        println!("随后 {}", rx.recv().unwrap());
    }
}
