fn main() {
    let mut text = String::from("A中B");
    let removed = text.remove(1);
    println!("removed={removed}, text={text}");
    println!("bytes={}", text.len());
}
