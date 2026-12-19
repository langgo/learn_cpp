use std::future;

#[tokio::main(flavor = "current_thread")]
async fn main() {
    let panicked = tokio::spawn(async {
        panic!("boom");
    });
    let error = panicked.await.unwrap_err();
    println!("panic={} cancelled={}", error.is_panic(), error.is_cancelled());
    let payload = error.into_panic();
    let message = payload.downcast_ref::<&str>().copied().unwrap_or("<non-str>");
    println!("payload={message}");

    let cancelled = tokio::spawn(async {
        future::pending::<()>().await;
    });
    cancelled.abort();
    let error = cancelled.await.unwrap_err();
    println!(
        "cancelled_panic={} cancelled={}",
        error.is_panic(),
        error.is_cancelled()
    );
}
