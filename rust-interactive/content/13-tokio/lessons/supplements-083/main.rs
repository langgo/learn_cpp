use tokio::sync::RwLock;
#[tokio::main(flavor = "current_thread")]
async fn main() {
    let lock = RwLock::new(vec![1, 2]);
    let r = lock.read().await;
    println!("try_write_err={}", lock.try_write().is_err());
    println!("second_read_ok={}", lock.try_read().is_ok());
    drop(r);
    let mut w = lock.write().await;
    w.push(3);
    println!("{:?}", *w);
}
