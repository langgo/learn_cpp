use std::sync::{Arc, Mutex};
#[tokio::main(flavor = "current_thread")]
async fn main() {
    let count = Arc::new(Mutex::new(0));
    let shared = count.clone();
    let task = tokio::spawn(async move {
        { let mut guard = shared.lock().unwrap(); *guard += 1; }
        tokio::task::yield_now().await;
    });
    task.await.unwrap();
    println!("count={}", *count.lock().unwrap());
    let async_lock = tokio::sync::Mutex::new(2);
    let mut guard = async_lock.lock().await;
    tokio::task::yield_now().await;
    *guard += 1;
    println!("async_count={guard}");
}
