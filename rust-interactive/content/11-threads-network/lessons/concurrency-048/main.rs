use std::sync::mpsc;
fn main() {
    let (tx, rx) = mpsc::channel();
    println!("preview_empty={}", rx.try_iter().next().is_none());
    tx.send(7).unwrap();
    println!("later={}", rx.recv().unwrap());
    drop(tx);
    println!("closed={}", rx.recv().is_err());
}
