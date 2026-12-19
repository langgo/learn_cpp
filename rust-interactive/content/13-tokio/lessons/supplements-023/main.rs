use std::time::Duration;
#[tokio::test(flavor = "current_thread", start_paused = true)]
async fn timer_expiry() {
    let timeout = tokio::time::timeout(Duration::from_secs(3), std::future::pending::<()>());
    tokio::pin!(timeout);
    tokio::select! {
        biased;
        _ = &mut timeout => panic!("计时器不应立即到期"),
        () = std::future::ready(()) => {},
    }
    tokio::time::advance(Duration::from_secs(4)).await;
    assert!(timeout.await.is_err(), "应观察到超时回执");
}
fn main() { println!("运行测试：cargo test"); }
