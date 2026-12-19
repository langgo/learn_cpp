fn main() {
    let text = String::from("\u{3000}a  b\t");
    let trimmed = text.trim();
    println!("trimmed={trimmed:?}");
    println!("original={text:?}");
    println!("only_space={:?}", " \t ".trim());
}
