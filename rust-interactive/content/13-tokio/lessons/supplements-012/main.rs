use std::time::Duration;
#[tokio::main(flavor = "current_thread")]
async fn main() {
    tokio::time::pause();
    let (tx, rx) = tokio::sync::oneshot::channel();
    let task = tokio::spawn(async move { tx.send("其他任务已推进").unwrap(); });
    tokio::time::sleep(Duration::from_secs(10)).await;
    let receipt = rx.await;
    let joined = task.await;
    joined.unwrap();
    println!("{}", receipt.unwrap());
}
