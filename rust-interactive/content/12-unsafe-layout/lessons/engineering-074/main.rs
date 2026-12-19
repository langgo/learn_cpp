fn main() {
    let key = "RUST_TUTORIAL_SET_VAR";
    let before = std::env::var_os(key);
    // SAFETY: 本独立程序始终单线程，不启动库后台线程；固定合法键值，其他进程的环境互不共享。
    unsafe { std::env::set_var(key, "ready"); }
    println!("value={:?}", std::env::var(key));
    // SAFETY: 仍是同一单线程环境；在打印后还原原有OsString值，不擅自删除调用方已有设置。
    unsafe {
        match before.as_ref() {
            Some(value) => std::env::set_var(key, value),
            None => std::env::remove_var(key),
        }
    }
    println!("restored={}", std::env::var_os(key) == before);
}
