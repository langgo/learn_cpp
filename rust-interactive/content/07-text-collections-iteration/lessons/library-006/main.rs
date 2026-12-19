fn main() {
    let suffix = String::from("文");
    let mut text = String::from("中");
    text.push('!');
    text.push_str(&suffix);
    println!("text={text}, suffix={suffix}");
    println!("bytes={}", text.len());
    let removed: Option<char> = text.pop();
    println!("removed={removed:?}, left={text}");
    let mut empty = String::new();
    println!("empty={:?}", empty.pop());
}
