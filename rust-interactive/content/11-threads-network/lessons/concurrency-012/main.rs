use std::{sync::mpsc, thread};
fn main() {
    let (tx, rx) = mpsc::channel();
    let first = tx.clone();
    let a = thread::spawn(move || {
        first.send((0, 1)).unwrap();
        first.send((0, 2)).unwrap();
    });
    let b = thread::spawn(move || {
        tx.send((1, 1)).unwrap();
        tx.send((1, 2)).unwrap();
    });
    let mut sequences = [Vec::new(), Vec::new()];
    for (producer, number) in rx { sequences[producer].push(number); }
    let a_result=a.join();let b_result=b.join();a_result.expect("first failed after both joins");b_result.expect("second failed after both joins");
    println!("来源0 {:?} 来源1 {:?}", sequences[0], sequences[1]);

}
