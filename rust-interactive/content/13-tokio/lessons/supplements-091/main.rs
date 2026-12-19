use std::time::Duration;
use tokio::sync::watch;

#[tokio::main(flavor = "current_thread")]
async fn main() {
    let (tx, mut rx) = watch::channel(10u32);
    let old = tx.send_replace(10);
    println!("old={old} marked={} value={}", rx.has_changed().unwrap(), *rx.borrow());
    let _ = rx.borrow_and_update();
    let result = tokio::time::timeout(Duration::from_millis(20), rx.changed()).await;
    println!("timed_out={} closed={}", result.is_err(), tx.is_closed());
    let (tx2, rx2) = watch::channel(1u32);
    drop(rx2);
    println!("send_without_receiver={}", tx2.send(2).is_err());
    println!("replace_without_receiver={}", tx2.send_replace(3));
}
