fn main() {
    let name = "rust";
    let joined = format!("{name}-{}", 2024);
    println!("joined={joined}");
    let static_text = concat!("rust-", "2024");
    println!("static={static_text}");
}
