use tokio::sync::Notify;
async fn ready_now(future: impl std::future::Future<Output = ()>) -> bool {
    tokio::select! {
        biased;
        _ = future => true,
        _ = std::future::ready(()) => false,
    }
}
#[tokio::main(flavor = "current_thread")]
async fn main() {
    let notice = Notify::new();
    let before_a = notice.notified();
    let before_b = notice.notified();
    notice.notify_waiters();
    let first = ready_now(before_a).await;
    let second = ready_now(before_b).await;
    let after = ready_now(notice.notified()).await;
    notice.notify_one();
    let one = ready_now(notice.notified()).await;
    println!("before=[{first}, {second}] after={after} one={one}");
}
