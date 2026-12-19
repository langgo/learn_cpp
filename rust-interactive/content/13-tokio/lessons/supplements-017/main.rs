#[tokio::main(flavor = "current_thread")]
async fn main() {
    let (tx, rx) = tokio::sync::oneshot::channel();
    let task = tokio::spawn(async move {
        let mut count = 0;
        count += 1;
        tx.send(count).unwrap();
        count
    });
    let receipt = rx.await;
    let joined = task.await;
    println!("确认={}", receipt.unwrap());
    println!("终值={}", joined.unwrap());

    let (reply, cancelled) = tokio::sync::oneshot::channel();
    drop(cancelled);
    let pending = reply.send(7).unwrap_err();
    println!("取消的确认值={pending}");
}
