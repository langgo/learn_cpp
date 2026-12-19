use std::time::Duration;
use tokio::time;
#[tokio::main(flavor = "current_thread")]
async fn main() {
    time::pause();
    let start = time::Instant::now();
    time::sleep(Duration::from_millis(30)).await;
    let result = time::timeout(Duration::from_millis(50), std::future::pending::<()>()).await;
    let elapsed = start.elapsed();
    println!("timeout_err={} elapsed_ge_80={}", result.is_err(), elapsed.as_millis() >= 80);
    let again = time::timeout(Duration::from_millis(20), std::future::pending::<()>()).await;
    println!("again_err={} total_ge_100={}", again.is_err(), start.elapsed().as_millis() >= 100);
}
