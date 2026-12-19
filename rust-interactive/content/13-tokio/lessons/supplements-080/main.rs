use tokio::runtime::{Handle, Runtime};

fn main() {
    println!("outside_try_err={}", Handle::try_current().is_err());
    let outside_panics = std::panic::catch_unwind(|| {
        let _ = Handle::current();
    })
    .is_err();
    println!("outside_current_panics={outside_panics}");

    let runtime: Runtime = tokio::runtime::Builder::new_current_thread().enable_all().build().unwrap();
    let handle = runtime.handle().clone();
    let inside_ok = runtime.block_on(async { Handle::try_current().is_ok() });
    println!("inside_ok={inside_ok}");

    let guard = handle.enter();
    println!("entered_ok={}", Handle::try_current().is_ok());
    drop(guard);
    println!("after_guard_err={}", Handle::try_current().is_err());
}
