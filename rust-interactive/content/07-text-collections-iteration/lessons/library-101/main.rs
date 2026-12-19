fn main() {
    let text = "中\n\"";
    println!("default={}", text.escape_default());
    println!("debug={}", text.escape_debug());
    println!("empty={}", "".escape_default());
}
