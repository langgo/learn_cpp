fn main() {
    let values = [String::from("first"), String::from("second")];
    let first = &values[0];
    println!("first={} all={:?}", first, values);
}
