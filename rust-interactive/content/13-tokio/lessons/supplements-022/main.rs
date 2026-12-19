#[tokio::test(flavor = "current_thread")]
async fn receipt_after_work() {
    let (tx, rx) = tokio::sync::oneshot::channel();
    let task = tokio::spawn(async move { tx.send(6).unwrap(); });
    let received = rx.await;
    let joined = task.await;
    joined.unwrap();
    assert_eq!(received.unwrap(), 6);
}
fn main() { println!("运行测试：cargo test"); }
