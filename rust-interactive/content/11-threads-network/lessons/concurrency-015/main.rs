use std::sync::mpsc::{self, TryRecvError};
fn main() {
    let (tx, rx) = mpsc::channel();
    println!("初始空 {}", matches!(rx.try_recv(), Err(TryRecvError::Empty)));
    tx.send(5).unwrap();
    println!("取值 {}", rx.try_recv().unwrap());
    let close = true;
    if close { drop(tx); }
    match rx.try_recv() {
        Err(TryRecvError::Empty) => println!("暂时空"),
        Err(TryRecvError::Disconnected) => println!("已断开"),
        Ok(value) => println!("新值 {value}"),
    }
}
