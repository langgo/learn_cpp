fn shorten<'a: 'b, 'b>(value: &'a str, _marker: &'b u8) -> &'b str {
    value
}
fn main() {
    let text = String::from("long");
    let marker = 1_u8;
    let view = shorten(&text, &marker);
    println!("{}", view);
}
