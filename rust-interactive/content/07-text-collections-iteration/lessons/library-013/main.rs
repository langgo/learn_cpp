fn main() {
    let text = "aaaa";
    let replaced = text.replace("aa", "X");
    println!("new={replaced}, original={text}");
    println!("empty_pattern={}", "中A".replace("", "|"));
}
