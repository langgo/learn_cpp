use std::sync::Arc;
use tokio::sync::Mutex;
#[tokio::main(flavor = "current_thread")]
async fn main() {
    let shared = Arc::new(Mutex::new(String::from("draft")));
    let task_lock = Arc::clone(&shared);
    let mut guard = task_lock.lock_owned().await;
    let worker = tokio::spawn(async move { guard.push('!'); guard.len() });
    println!("joined_len={}", worker.await.unwrap());
    let text = shared.lock().await;
    println!("text={}", text.as_str());
}
