use std::{sync::mpsc,thread};
fn main(){
    let (tx, rx) = mpsc::channel();
    for item in ["A", "B", "C"] {
        tx.send(item).unwrap();
    }
    drop(tx);
    let (first, rx) = thread::spawn(move || {
        let first = rx.recv().unwrap();
        (first, rx)
    }).join().unwrap();
    let remaining: Vec<_> = rx.into_iter().collect();
    println!("first={first} remaining={remaining:?}");
}
