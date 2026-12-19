fn main() {
    let mut source = [7, 0, 9].into_iter().peekable();
    let mut prefix = Vec::new();
    while let Some(&value) = source.peek() {
        if value == 0 { break; }
        prefix.push(value);
        source.next();
    }
    println!("prefix={prefix:?} next={:?}", source.next());
}
