use std::{rc::Rc, sync::mpsc::{self, Sender}, thread};
fn require_send_sync<T: Send + Sync>() {}
fn main() {
    let (local_tx, local_rx) = mpsc::channel::<Rc<String>>();
    local_tx.send(Rc::new(String::from("local"))).unwrap();
    println!("local={}", local_rx.recv().unwrap());
    require_send_sync::<Sender<String>>();
    require_send_sync::<Sender<std::cell::Cell<u32>>>();
    require_send_sync::<mpsc::SyncSender<std::cell::Cell<u32>>>();
    let (shared_tx, shared_rx) = mpsc::channel::<u32>();
    thread::scope(|scope| {
        for value in [1, 2, 3] {
            let sender = &shared_tx;
            scope.spawn(move || sender.send(value).unwrap());
        }
    });
    drop(shared_tx);
    let mut values: Vec<_> = shared_rx.into_iter().collect();
    values.sort();
    println!("shared={values:?}");
}
