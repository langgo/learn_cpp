#[tokio::main(flavor = "current_thread")]
async fn main() {
    let (tx, rx) = tokio::sync::oneshot::channel();
    let handle = tokio::spawn(async move {
        tx.send(9).unwrap();
        18
    });
    let receipt = rx.await;
    let joined = handle.await;
    println!("确认={}", receipt.unwrap());
    println!("返回={}", joined.unwrap());
}
