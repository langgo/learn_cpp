fn accept_static<T: 'static>(value: T) -> T {
    value
}
fn main() {
    let text = String::from("owned");
    let owned = accept_static(text);
    println!("{}", owned);
}
