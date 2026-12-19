fn main() {
    let text = String::from("a中b");
    let middle = &text[1..4];
    println!("middle={} bytes={}", middle, middle.len());
}
