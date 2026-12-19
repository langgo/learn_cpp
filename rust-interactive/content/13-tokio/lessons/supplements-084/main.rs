use tokio::sync::mpsc;
#[tokio::main(flavor = "current_thread")]
async fn main() {
    let (tx, mut rx) = mpsc::channel::<i32>(1);
    let permit = tx.reserve().await.unwrap();
    println!("try_send_full={}", matches!(tx.try_send(1), Err(mpsc::error::TrySendError::Full(1))));
    drop(permit);
    println!("send_after_drop={}", tx.try_send(5).is_ok());
    println!("recv={:?}", rx.recv().await);
}
