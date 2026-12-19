fn main() {
    let text = "  Rust\tGo\u{3000}C++  ";
    let mut count = 0;
    for word in text.split_whitespace() {
        println!("word={word}");
        count += 1;
    }
    println!("words={count}");

    let labels = "East\u{a0}Garden\tReady";
    let unicode = labels.split_whitespace().count();
    let ascii: Vec<_> = labels.split_ascii_whitespace().collect();
    println!("unicode={unicode} ascii={} kept_nbsp={}", ascii.len(), ascii[0].contains('\u{a0}'));
}
