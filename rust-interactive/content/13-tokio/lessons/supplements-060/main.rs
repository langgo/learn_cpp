use tokio::sync::watch;
fn main() {
    let (tx, rx) = watch::channel(10);
    let first = tx.send_if_modified(|value| {
        *value = 20;
        false
    });
    println!("first={first} changed={}", rx.has_changed().unwrap());
    println!("value={}", *rx.borrow());
    let second = tx.send_if_modified(|value| {
        *value = 30;
        true
    });
    println!("second={second} changed={}", rx.has_changed().unwrap());
    println!("value={}", *rx.borrow());
}
