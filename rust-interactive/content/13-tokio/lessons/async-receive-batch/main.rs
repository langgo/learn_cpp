async fn receive_batch() {
    let (tx, mut rx) = tokio::sync::mpsc::channel(2);
    tx.send(41).await.unwrap();
    tx.send(42).await.unwrap();

    let mut jobs = vec![40];
    let paused = rx.recv_many(&mut jobs, 0).await;
    println!("paused={paused} jobs={jobs:?}");

    drop(tx);
    let received = rx.recv_many(&mut jobs, 2).await;
    let drained = rx.recv_many(&mut jobs, 2).await;
    println!("received={received} drained={drained} jobs={jobs:?}");
}

#[tokio::main(flavor = "current_thread")]
async fn main() { receive_batch().await; }
