fn text_length(text: String) -> usize {
    println!("convert");
    text.len()
}

fn main() {
    let present = Some(String::from("rust"));
    let missing: Option<String> = None;
    let first: Option<usize> = present.map(text_length);
    let second: Option<usize> = missing.map(text_length);
    println!("{:?} {:?}", first, second);
}
