use std::time::Duration;
use tokio::time::sleep;
fn main() {
    let rt = tokio::runtime::Builder::new_current_thread().enable_time().build().unwrap();
    let early = std::panic::catch_unwind(std::panic::AssertUnwindSafe(|| {
        rt.block_on(sleep(Duration::ZERO));
    }));
    println!("early_panic={}", early.is_err());
    rt.block_on(async { sleep(Duration::ZERO).await });
    println!("inside_done=true");
}
