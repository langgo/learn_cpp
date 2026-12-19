use std::sync::Arc;
use tokio::sync::Mutex;
#[tokio::main(flavor = "current_thread")]
async fn main() {
    let shared = Arc::new(Mutex::new(1));
    let guard = shared.lock().await;
    println!("held_try_error={}", shared.try_lock().is_err());
    drop(guard);
    let task_lock = Arc::clone(&shared);
    let worker = tokio::spawn(async move {
        let mut guard = task_lock.lock_owned().await;
        *guard = -1;
        panic!("update interrupted");
    });
    println!("task_panicked={}", worker.await.unwrap_err().is_panic());
    let owned = Arc::clone(&shared).try_lock_owned().unwrap();
    println!("after_panic={}", *owned);
}
