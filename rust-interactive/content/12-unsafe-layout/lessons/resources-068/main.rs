fn intern(text: String) -> &'static str {
    Box::leak(text.into_boxed_str())
}

fn main() {
    let name = format!("cfg-{}", "fast");
    let kept = intern(name);
    println!("kept={kept} len={}", kept.len());
}
