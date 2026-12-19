use tokio::sync::Notify;
#[tokio::main(flavor = "current_thread")]
async fn main() {
    let notice = Notify::new();
    let first = notice.notified();
    let second = notice.notified();
    tokio::pin!(first, second);
    let register = true;
    let registered = if register { first.as_mut().enable() } else { false };
    let other = if register { second.as_mut().enable() } else { false };
    println!("already_ready={registered},{other}");
    notice.notify_one();
    notice.notify_one();
    let first_ready = tokio::select! { biased; () = first.as_mut() => true, () = std::future::ready(()) => false };
    let second_ready = tokio::select! { biased; () = second.as_mut() => true, () = std::future::ready(()) => false };
    println!("ready={first_ready},{second_ready}");
}
