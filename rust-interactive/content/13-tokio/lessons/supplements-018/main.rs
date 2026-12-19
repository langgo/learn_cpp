struct Mark(u8);
impl Drop for Mark {
    fn drop(&mut self) { println!("drop={}", self.0); }
}

#[tokio::main(flavor = "current_thread")]
async fn main() {
    let (tx, mut rx) = tokio::sync::mpsc::channel(2);
    tx.send(4).await.unwrap();
    tx.send(5).await.unwrap();
    rx.close();
    let rejected = tx.send(6).await.unwrap_err();
    println!("send_rejected=true value={} closed={}", rejected.0, tx.is_closed());
    let mut total = 0;
    while let Some(value) = rx.recv().await { total += value; }
    println!("drained={total}");

    let (drop_tx, drop_rx) = tokio::sync::mpsc::channel(1);
    drop_tx.send(Mark(9)).await.unwrap();
    drop(drop_rx);
    let returned = drop_tx.send(Mark(10)).await.unwrap_err();
    println!("drop_closed={} returned={}", drop_tx.is_closed(), returned.0.0);
    drop(returned);

}
