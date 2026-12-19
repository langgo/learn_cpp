fn main() {
    let text = "e\u{301}";
    println!("bytes={}, scalars={}", text.len(), text.chars().count());
    for byte in text.bytes() {
        println!("byte={byte}");
    }
    for scalar in text.chars() {
        println!("scalar=U+{:04X}", scalar as u32);
    }
}
