use tokio::sync::Notify;
#[tokio::main(flavor = "current_thread")]
async fn main(){
    let notice = Notify::new();
    notice.notify_one();
    notice.notify_one();
    notice.notified().await;
    println!("first_notice=ready");

    let second = notice.notified();
    tokio::pin!(second);
    let ready = tokio::select! {
        biased;
        () = &mut second => true,
        () = std::future::ready(()) => false,
    };
    println!("second_ready={ready}");
    notice.notify_one();
    second.await;
    println!("second_notice=ready");
}
