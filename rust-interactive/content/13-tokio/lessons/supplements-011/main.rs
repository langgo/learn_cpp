use std::sync::{Arc, atomic::{AtomicBool, Ordering}};
struct Mark(Arc<AtomicBool>);
impl Drop for Mark { fn drop(&mut self) { self.0.store(true, Ordering::SeqCst); } }
#[tokio::main(flavor = "current_thread")]
async fn main() {
    let dropped = Arc::new(AtomicBool::new(false));
    let mark = Mark(dropped.clone());
    let (entered, receipt) = tokio::sync::oneshot::channel();
    let task = tokio::spawn(async move {
        let _mark = mark;
        entered.send(()).unwrap();
        std::future::pending::<()>().await;
    });
    let entered = receipt.await;
    task.abort();
    let joined = task.await;
    entered.unwrap();
    let error = joined.unwrap_err();
    println!("cancelled={} dropped={}", error.is_cancelled(), dropped.load(Ordering::SeqCst));
}
