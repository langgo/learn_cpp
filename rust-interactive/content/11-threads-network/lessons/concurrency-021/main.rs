use std::{rc::Rc,sync::{Arc,Mutex},thread};
fn main() {
    let counter = Arc::new(Mutex::new(0));
    let mut handles = Vec::new();
    for _ in 0..2 {
        let shared = counter.clone();
        handles.push(thread::spawn(move || {
            for _ in 0..5 { *shared.lock().unwrap() += 1; }
        }));
    }
    let results:Vec<_>=handles.into_iter().map(|handle|handle.join()).collect();
    for result in results{result.expect("worker failed after all joins");}
    let local = Rc::new(1);
    println!("计数 {} 本地 {}", *counter.lock().unwrap(), *local);

}
