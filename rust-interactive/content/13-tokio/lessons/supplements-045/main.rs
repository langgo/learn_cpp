use tokio::sync::watch;

#[tokio::main(flavor = "current_thread")]
async fn main() {
    let (tx, mut rx) = watch::channel("queued");
    let publisher = tokio::spawn(async move {
        tx.send("building").unwrap();
        tx.send("done").unwrap();
    });
    publisher.await.unwrap();

    println!("current={}", *rx.borrow());
    while rx.changed().await.is_ok() {
        println!("changed={}", *rx.borrow_and_update());
    }
    println!("closed");

    let (tx, initial) = watch::channel(15);
    drop(initial);
    let rejected = tx.send(30).unwrap_err().0;
    println!("rejected={rejected} current={}", *tx.subscribe().borrow());
    let previous = tx.send_replace(45);
    let later = tx.subscribe();
    println!("replaced={previous} current={} changed={}", *later.borrow(), later.has_changed().unwrap());
}
