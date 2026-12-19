fn main() {
    let pair = (String::from("name"), 8_i32);
    let name = pair.0;
    println!("name={} remaining={}", name, pair.1);
}
