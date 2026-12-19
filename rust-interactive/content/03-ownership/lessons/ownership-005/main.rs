fn main() {
    let original = String::from("tea");
    let mut cloned = original.clone();
    cloned.push_str("!");
    println!("original={} cloned={}", original, cloned);
}
