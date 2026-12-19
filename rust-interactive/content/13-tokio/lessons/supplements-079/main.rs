use std::sync::atomic::{AtomicUsize, Ordering};
use std::time::Duration;
use tokio::sync::OnceCell;

#[tokio::main(flavor = "current_thread")]
async fn main() {
    tokio::time::pause();
    let cell = OnceCell::new();
    let calls = AtomicUsize::new(0);
    let init = || async {
        calls.fetch_add(1, Ordering::SeqCst);
        tokio::time::sleep(Duration::from_millis(50)).await;
        42
    };
    let during_none = cell.get().is_none();
    let cancelled = tokio::time::timeout(Duration::from_millis(10), cell.get_or_init(init))
        .await
        .is_err();
    let after_cancel_none = cell.get().is_none();
    let value = cell.get_or_init(init).await;
    println!(
        "during_none={during_none} cancelled={cancelled} after_cancel_none={after_cancel_none} value={value} calls={}",
        calls.load(Ordering::SeqCst)
    );
}
