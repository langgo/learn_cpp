fn main() {
    println!("built_for={}", env!("CARGO_PKG_NAME"));
    println!("optional={:?}", option_env!("CARGO_PKG_NAME"));
    println!("runtime={}", std::env::var("CARGO_PKG_NAME").unwrap_or_else(|_| "unset".to_string()));
    let runtime_env = std::env::var("LESSON_RUNTIME_FLAG").unwrap_or_else(|_| "missing".to_string());
    println!("flag={runtime_env}");
}
