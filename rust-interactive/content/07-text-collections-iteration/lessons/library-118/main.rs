fn main() {
    let mut s = String::from("abcdef");
    let removed: String = s.drain(1..3).collect();
    println!("removed = {removed}");
    println!("left = {s}");

    let mut t = String::from("a\u{e9}bc");
    let removed2: String = t.drain(1..3).collect();
    println!("utf8 removed = {removed2}");
    println!("utf8 left = {t}");
}
