use std::sync::Arc;
use tokio::sync::Barrier;
#[tokio::main(flavor = "current_thread")]
async fn main() {
    let barrier = Arc::new(Barrier::new(2));
    let mut tasks = Vec::new();
    for _ in 0..2 {
        let b = Arc::clone(&barrier);
        tasks.push(tokio::spawn(async move { b.wait().await.is_leader() }));
    }
    let mut results = Vec::new();
    for task in tasks { results.push(task.await); }
    let mut leaders = 0;
    for result in results { if result.unwrap() { leaders += 1; } }
    println!("leaders={leaders}");
}
