#[tokio::main(flavor = "current_thread")]
async fn main() {
    let (tx, mut rx) = tokio::sync::mpsc::channel(1);
    tx.send(1).await.unwrap();
    println!("full={}", matches!(tx.try_send(2), Err(tokio::sync::mpsc::error::TrySendError::Full(2))));
    let sending = tx.send(3);
    tokio::pin!(sending);
    let ready = tokio::select! {
        biased;
        result = &mut sending => { result.unwrap(); true },
        () = std::future::ready(()) => false,
    };
    println!("send_ready={ready}");
    println!("first={}", rx.recv().await.unwrap());
    sending.await.unwrap();
    println!("second={}", rx.recv().await.unwrap());

}
