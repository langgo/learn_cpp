use tokio::sync::mpsc;
#[tokio::main(flavor = "current_thread")]
async fn main() {
    let (tx, mut rx) = mpsc::channel::<u32>(1);
    tx.send(7).await.unwrap();
    rx.close();
    tx.closed().await;
    println!("closed={} taken={:?}", tx.is_closed(), rx.recv().await);
    println!("ended={} send_error={}", rx.recv().await.is_none(), tx.send(8).await.is_err());
}
