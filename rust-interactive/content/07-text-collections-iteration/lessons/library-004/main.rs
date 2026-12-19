fn main() {
    let text = "A中B";
    println!("valid={:?}", text.get(1..4));
    println!("middle={:?}", text.get(2..4));
    println!("empty={:?}", text.get(5..5));
    println!("direct={}", &text[1..4]);

    let mut repeated = String::from(text);
    if repeated.get(1..4).is_some() {
        repeated.extend_from_within(1..4);
    }
    println!("repeated={repeated}");
}
