use std::sync::mpsc::{self, TryRecvError};
fn main() {
    let (tx, rx) = mpsc::channel();
    let extra = tx.clone();
    tx.send(2).unwrap(); extra.send(1).unwrap();
    drop(extra);
    let close = true;
    if close { drop(tx); }
    if close {
        let mut values: Vec<_> = rx.iter().collect();
        values.sort();
        println!("排空 {values:?}");
    } else {
        println!("消息 {} {}", rx.try_recv().unwrap(), rx.try_recv().unwrap());
        println!("仍连接 {}", matches!(rx.try_recv(), Err(TryRecvError::Empty)));
    }
}
