use std::{sync::OnceLock, thread};
fn main() {
    let cell = OnceLock::new();
    let first_succeeds = false;
    thread::scope(|scope| {
        let handle = scope.spawn(|| {
            cell.get_or_init(|| {
                if first_succeeds { 7 } else { panic!("首次失败") }
            });
        });
        println!("首次成功 {}", handle.join().is_ok());
    });
    println!("未初始化 {}", cell.get().is_none());
    let value = cell.get_or_init(|| 8);
    println!("最终 {value}");
}
